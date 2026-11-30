#pragma once

#include <glm/vec3.hpp>
#include <span>

namespace solar {
    struct MovingSphere {
        glm::dvec3 previousCentre;
        glm::dvec3 centre;
        double radius;
    };

    // Resolve a camera move against body motion over the same frame, in kilometres.
    glm::dvec3 slideCamera(glm::dvec3 start, glm::dvec3 end, std::span<const MovingSphere> bodies,
                           glm::dvec3 up = {0, 1, 0}, double flightSeconds = 0.0);
} // namespace solar
