#include "assets.hpp"
#include "astronomy/moons.hpp"
#include "astronomy/planet_orientation.hpp"
#include "mesh/mesh.hpp"
#include <cmath>
#include <glm/geometric.hpp>
#include <iostream>
#include <stdexcept>

int main(int argc, char** argv) {
    try {
        const auto rings = solar::Mesh::createRings(1.3, 2.3, 12);
        if (rings.texcoords().size() != rings.vertices().size())
            throw std::runtime_error{"Ring texture coordinates are missing"};
        for (std::size_t i = 0; i < rings.vertices().size(); ++i) {
            const auto radius = glm::length(rings.vertices()[i]);
            const float expected = radius < 1.8f ? 0.0f : 1.0f;
            if (rings.texcoords()[i].x != expected)
                throw std::runtime_error{"Incorrect radial ring texture coordinate"};
        }
        const auto resolveAsset = solar::assetsFromDirectory(argc > 1 ? argv[1] : "assets");
        solar::loadOrientationModels(resolveAsset(solar::Asset::PlanetaryConstants).c_str());
        solar::Ephemeris ephemeris{resolveAsset(solar::Asset::PlanetaryEphemeris),
                                   resolveAsset(solar::Asset::SatelliteEphemeris).c_str()};
        constexpr solar::Body bodies[] = {solar::Body::Mercury,       solar::Body::Venus,
                                          solar::Body::Earth,         solar::Body::Moon,
                                          solar::Body::MarsSystem,    solar::Body::JupiterSystem,
                                          solar::Body::SaturnSystem,  solar::Body::UranusSystem,
                                          solar::Body::NeptuneSystem, solar::Body::PlutoSystem};
        for (double utc : {946728000.0, 1735689600.0, 1893456000.0}) {
            for (auto body : bodies) {
                const auto m = solar::orientation(body, utc);
                const glm::vec3 x{m[0]}, y{m[1]}, z{m[2]};
                if (!std::isfinite(x.x) || std::abs(glm::length(x) - 1) > 1e-5 || std::abs(glm::length(y) - 1) > 1e-5 ||
                    std::abs(glm::dot(x, y)) > 1e-5 || glm::dot(glm::cross(x, y), z) < 0.99999f)
                    throw std::runtime_error{"Invalid body orientation matrix"};
            }
            for (const auto& moon : solar::majorMoons) {
                const auto relativePosition = [&](double time) {
                    return ephemeris.position(moon.id, time) - ephemeris.position(moon.planet, time);
                };
                const auto offset = relativePosition(utc);
                const auto distance = glm::length(offset);
                const auto axes = solar::bodyAxesKm(moon.id);
                const auto state = solar::orientation(moon.id, utc);
                if (!(distance > 9000 && distance < 3800000 && glm::length(relativePosition(utc + 3600) - offset) > 100 &&
                      axes.x >= axes.y && axes.y > 0 && axes.z > 0 &&
                      glm::dot(glm::cross(glm::vec3(state[0]), glm::vec3(state[1])), glm::vec3(state[2])) > 0.99999f))
                    throw std::runtime_error{std::string{"Invalid orbit, axes or orientation for "} + moon.name};
            }
            // Pluto and Charon both orbit a barycentre outside Pluto's surface.
            const double plutoOffset = glm::length(ephemeris.position(solar::Body::Pluto, utc) -
                                                   ephemeris.position(solar::Body::PlutoSystem, utc));
            if (!(plutoOffset > 2000 && plutoOffset < 2300))
                throw std::runtime_error{"Incorrect Pluto barycentre offset"};

            // The Moon's zero-longitude face should point roughly toward Earth.
            const auto moon = solar::orientation(solar::Body::Moon, utc);
            const auto towardEarth = glm::normalize(ephemeris.position(solar::Body::Earth, utc) -
                                                    ephemeris.position(solar::Body::Moon, utc));
            if (glm::dot(glm::dvec3{moon[0]}, towardEarth) < 0.95)
                throw std::runtime_error{"Lunar prime meridian does not face Earth"};
        }
        const auto first = solar::orientation(solar::Body::MarsSystem, 1735689600.0);
        solar::orientation(solar::Body::MarsSystem, 1735700000.0);
        const auto repeat = solar::orientation(solar::Body::MarsSystem, 1735689600.0);
        if (glm::length(glm::vec3(first[0] - repeat[0])) > 1e-7f)
            throw std::runtime_error{"Orientation depends on evaluation order"};
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
