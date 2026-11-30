#include "camera_collision.hpp"

#include <algorithm>
#include <cmath>
#include <glm/geometric.hpp>
#include <limits>

namespace solar {
    static double contactTime(glm::dvec3 offset, glm::dvec3 movement, double radius) {
        constexpr double noContact = std::numeric_limits<double>::infinity();
        const double distance = glm::length(offset);
        if (distance < radius)
            return 0.0;

        const double speed = glm::length(movement);
        if (speed == 0.0)
            return noContact;

        const glm::dvec3 direction = movement / speed;
        const double approach = -glm::dot(offset, direction);
        if (approach <= 0.0)
            return noContact;

        const glm::dvec3 perpendicular = glm::cross(offset, direction);
        const double chordSquared = radius * radius - glm::dot(perpendicular, perpendicular);
        if (chordSquared <= 0.0)
            return noContact;

        // Use the product of the quadratic roots to avoid cancellation near the surface.
        const double hitDistance = (distance - radius) * (distance + radius) /
                                   (approach + std::sqrt(chordSquared));
        return hitDistance / speed;
    }

    glm::dvec3 slideCamera(glm::dvec3 start, glm::dvec3 end, std::span<const MovingSphere> bodies,
                           glm::dvec3 up, double flightSeconds) {
        double frameTime = 0.0;
        constexpr int maxContacts = 8;
        for (int iteration = 0; iteration < maxContacts; ++iteration) {
            double firstHit = 1.0;
            const MovingSphere* obstacle = nullptr;
            for (const auto& body : bodies) {
                const glm::dvec3 centre = body.previousCentre + (body.centre - body.previousCentre) * frameTime;
                const double hit = contactTime(start - centre, (end - start) - (body.centre - centre), body.radius);
                if (hit < firstHit) {
                    firstHit = hit;
                    obstacle = &body;
                }
            }
            if (!obstacle)
                return end;

            frameTime += (1.0 - frameTime) * firstHit;
            const glm::dvec3 centre = obstacle->previousCentre +
                                      (obstacle->centre - obstacle->previousCentre) * frameTime;
            const glm::dvec3 contact = start + (end - start) * firstHit;
            const glm::dvec3 offset = contact - centre;
            const double offsetLength = glm::length(offset);
            const glm::dvec3 normal = offsetLength > 0.0 ? offset / offsetLength : up;
            const glm::dvec3 bodyRemaining = obstacle->centre - centre;
            glm::dvec3 relativeMotion = end - contact - bodyRemaining;
            const double inward = -glm::dot(relativeMotion, normal);
            if (inward > 0.0) {
                relativeMotion += normal * inward;

                // Limit skimming speed so a long interplanetary step can't fling the
                // camera sideways. A direct hit needs an explicit tangent to get around.
                const double skimLimit = obstacle->radius * 4.0 * flightSeconds * (1.0 - frameTime);
                if (skimLimit > 0.0) {
                    const double tangentLength = glm::length(relativeMotion);
                    const double skim = std::clamp(tangentLength, std::min(inward, skimLimit), skimLimit);
                    glm::dvec3 tangent = relativeMotion;
                    if (tangentLength < skim * 0.01) {
                        tangent = glm::cross(normal, up);
                        if (glm::length(tangent) < 1e-6)
                            tangent = glm::cross(normal, glm::dvec3{1, 0, 0});
                    }
                    relativeMotion = glm::normalize(tangent) * skim;
                }
            }

            // Start just outside the surface so the next sweep can detect other bodies.
            const double skin = std::max(1e-6, obstacle->radius * 1e-8);
            start = centre + normal * (obstacle->radius + skin);
            end = start + bodyRemaining + relativeMotion;
        }

        return start;
    }
} // namespace solar
