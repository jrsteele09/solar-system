#include "scene/camera_collision.hpp"

#include <array>
#include <glm/geometric.hpp>
#include <iostream>
#include <stdexcept>

int main() {
    using solar::MovingSphere;
    using solar::slideCamera;
    constexpr glm::dvec3 origin{0.0};
    try {
        // A planet can cross the entire camera position between frames.
        constexpr std::array moving{MovingSphere{{-3, 0, 0}, {3, 0, 0}, 1.0}};
        const auto pushed = slideCamera(origin, origin, moving);
        if (glm::length(pushed - glm::dvec3{4, 0, 0}) > 1e-4)
            throw std::runtime_error{"Moving planet failed to push the camera ahead of its surface"};

        constexpr std::array stationary{MovingSphere{origin, origin, 1.0}};
        constexpr glm::dvec3 start{-3, 0, 0};
        constexpr glm::dvec3 goal{3, 0, 0};
        auto camera = slideCamera(start, goal, stationary, {0, 1, 0}, 1.0 / 60);
        if (!(camera.x < 0 && glm::length(camera) > 1.0 && camera.z != 0.0))
            throw std::runtime_error{"Head-on flight did not begin to skim the surface"};
        for (int frame = 0; frame < 120 && camera != goal; ++frame) {
            camera = slideCamera(camera, goal, stationary, {0, 1, 0}, 1.0 / 60);
            if (glm::length(camera) < 1.0)
                throw std::runtime_error{"Flight entered the planet during a detour"};
        }
        if (camera != goal)
            throw std::runtime_error{"Flight did not resume its approach after skimming"};

        constexpr glm::dvec3 grazingStart{-3, 0.5, 0};
        constexpr glm::dvec3 distantGoal{1e8, 0.5, 0};
        const auto skimmed = slideCamera(grazingStart, distantGoal, stationary, {0, 1, 0}, 1.0 / 60);
        if (!(skimmed.y > grazingStart.y && glm::length(skimmed) > 1.0 && glm::length(skimmed) < 1.01))
            throw std::runtime_error{"A long, glancing step did not stay close to the surface"};

        constexpr glm::dvec3 clearStart{-3, 2, 0};
        constexpr glm::dvec3 clearGoal{3, 2, 0};
        if (slideCamera(clearStart, clearGoal, stationary) != clearGoal)
            throw std::runtime_error{"A clear flight was deflected"};
        if (glm::length(slideCamera(origin, origin, stationary)) < 1.0)
            throw std::runtime_error{"An overlapping camera was not pushed out"};
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
