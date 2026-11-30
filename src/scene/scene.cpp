#include "scene.hpp"
#include "astronomy/moons.hpp"
#include "astronomy/planet_orientation.hpp"
#include "celestial/celestial_body.hpp"

#include <algorithm>
#include <glm/geometric.hpp>
#include <rlgl.h>
#include <stdexcept>

namespace solar {
    // Mean radii in kilometres. DE442s uses system barycentres for the outer planets.
    constexpr double sunRadiusKm = 695700.0;
    constexpr double mercuryRadiusKm = 2439.4;
    constexpr double venusRadiusKm = 6051.8;
    constexpr double earthRadiusKm = 6371.0084;
    constexpr double marsRadiusKm = 3389.5;
    constexpr double jupiterRadiusKm = 69911.0;
    constexpr double saturnRadiusKm = 58232.0;
    constexpr double uranusRadiusKm = 25362.0;
    constexpr double neptuneRadiusKm = 24622.0;
    constexpr double plutoRadiusKm = 1188.3;

    constexpr float saturnRingInnerRadiusRatio = 74658.0f / static_cast<float>(saturnRadiusKm);
    constexpr float saturnRingOuterRadiusRatio = 136780.0f / static_cast<float>(saturnRadiusKm);

    // Cloud texture URL and dimensions
    constexpr const char* earthCloudsUrl = "https://clouds.matteason.co.uk/images/2048x1024/clouds.jpg";
    constexpr int earthCloudsWidth = 2048;
    constexpr int earthCloudsHeight = 1024;

    Scene::Scene(double utcSeconds, double kmPerSceneUnit, const AssetResolver& resolveAsset)
        : ephemeris_(resolveAsset(Asset::PlanetaryEphemeris), resolveAsset(Asset::SatelliteEphemeris).c_str()),
          surfaceShader_(resolveAsset(Asset::SurfaceVertexShader).c_str(),
                         resolveAsset(Asset::SurfaceFragmentShader).c_str()),
          sunGlow_(resolveAsset(Asset::SunGlowShader).c_str()), stars_(resolveAsset(Asset::StarCatalogue).c_str()) {

        loadOrientationModels(resolveAsset(Asset::PlanetaryConstants).c_str());

        const Mesh planetSphereMesh = Mesh::createSphere(1.0f, 96, 160);

        // Lambda to create a celestial body builder with common settings.
        auto body = [&](Body id, double radius, Asset texture) {
            CelestialBody::Builder builder{planetSphereMesh, radius / kmPerSceneUnit};
            builder.id(id)
                .position(ephemeris_.position(id, utcSeconds))
                .surface(resolveAsset(texture))
                .surfaceShader(surfaceShader_)
                .orientation([id](double utc, double) {
                    auto rotation = orientation(id, utc);
                    if (id == Body::Pluto) {
                        // NASA's Pluto map is centred near 180 degrees longitude;
                        // the sphere mesh places the centre of its map at zero.
                        rotation[0] = -rotation[0];
                        rotation[2] = -rotation[2];
                    }
                    return rotation;
                });
            return builder;
        };

        auto addMoon = [&](const MoonInfo& moon, const Mesh& mesh, double meshScaleKm) {
            CelestialBody::Builder builder{mesh, meshScaleKm / kmPerSceneUnit};
            builder.id(moon.id)
                .position(ephemeris_.position(moon.id, utcSeconds))
                .orientation([id = moon.id](double utc, double) { return orientation(id, utc); })
                .surface(resolveAsset(moon.texture), moon.maxTextureWidth)
                .surfaceShader(surfaceShader_);
            if (moon.id == Body::Titan)
                builder.cloudCover(resolveAsset(Asset::TitanCloudTexture));
            bodies_.push_back(builder.build());
        };

        auto addSystem = [&](std::unique_ptr<CelestialBody> body) {
            const Body planetId = body->id();
            bodies_.push_back(std::move(body));

            for (const auto& moon : majorMoons) {
                if (moon.planet != planetId)
                    continue;

                if (moon.shapeModel) {
                    const auto path = resolveAsset(*moon.shapeModel);
                    const auto shape = Mesh::loadSbmtObj(path);
                    addMoon(moon, shape, 1.0); // The shape model is already in kilometres.
                } else {
                    const auto axes = bodyAxesKm(moon.id);
                    const double radiusKm = (axes.x + axes.y + axes.z) / 3.0;
                    addMoon(moon, planetSphereMesh, radiusKm);
                }
            }
        };

        // Add the SUN
        const Mesh sunSphereMesh = Mesh::createSphere(
            1.0f, 32, 64); // The Sun is drawn with a glow, so it doesn't need a high-resolution mesh.

        bodies_.push_back(CelestialBody::Builder{sunSphereMesh, sunRadiusKm / kmPerSceneUnit}
                              .id(Body::Sun)
                              .position(ephemeris_.position(Body::Sun, utcSeconds))
                              .style(SurfaceStyle::Solid)
                              .color(Color{255, 255, 248, 255})
                              .addEffect(sunGlow_)
                              .build());

        // Add the PLANETS
        addSystem(body(Body::Mercury, mercuryRadiusKm, Asset::MercuryTexture).build());
        addSystem(body(Body::Venus, venusRadiusKm, Asset::VenusTexture).build());
        addSystem(body(Body::Earth, earthRadiusKm, Asset::EarthTexture)
                      .nightLights(resolveAsset(Asset::EarthNightTexture))
                      .clouds({earthCloudsUrl, earthCloudsWidth, earthCloudsHeight})
                      .build());
        addSystem(body(Body::Mars, marsRadiusKm, Asset::MarsTexture).build());
        addSystem(body(Body::Jupiter, jupiterRadiusKm, Asset::JupiterTexture).build());
        addSystem(
            body(Body::Saturn, saturnRadiusKm, Asset::SaturnTexture)
                .rings(resolveAsset(Asset::SaturnRingTexture), saturnRingInnerRadiusRatio, saturnRingOuterRadiusRatio)
                .build());
        addSystem(body(Body::Uranus, uranusRadiusKm, Asset::UranusTexture).build());
        addSystem(body(Body::Neptune, neptuneRadiusKm, Asset::NeptuneTexture).build());
        addSystem(body(Body::Pluto, plutoRadiusKm, Asset::PlutoTexture).build());
    }

    const CelestialBody& Scene::getCelestialBody(Body id) const {
        const auto entry = std::find_if(bodies_.begin(), bodies_.end(),
                                        [centre = planetCentre(id)](const auto& item) { return item->id() == centre; });

        if (entry == bodies_.end()) {
            throw std::out_of_range{"Body is not in the scene"};
        }

        return **entry;
    }

    CelestialBody& Scene::getCelestialBody(Body id) {
        const auto entry = std::find_if(bodies_.begin(), bodies_.end(),
                                        [centre = planetCentre(id)](const auto& item) { return item->id() == centre; });
        if (entry == bodies_.end()) {
            throw std::out_of_range{"Body is not in the scene"};
        }
        return **entry;
    }

    void Scene::update(double utc, double elapsedSeconds) {
        currentUtc_ = utc;
        for (const auto& body : bodies_)
            body->update(ephemeris_, utc, elapsedSeconds);
    }

    void Scene::draw(const Camera& camera, float elapsedSeconds) const {
        const int screenHeight = std::max(GetScreenHeight(), 1);
        const float aspectRatio = static_cast<float>(GetScreenWidth()) / screenHeight;
        double farDistance = 4000.0;
        double nearDistance = RL_CULL_DISTANCE_NEAR;

        for (const auto& entry : bodies_) {
            const auto& body = *entry;
            const Vector3 position = camera.relativeScenePosition(body.positionKm());
            const glm::vec3 relativePosition{position.x, position.y, position.z};
            // At the Martian moons the default near plane is larger than the whole body.
            const double clearance = glm::length(relativePosition) - body.radiusSceneUnits();
            nearDistance = std::min(nearDistance, std::max(0.000001, clearance * 0.25));
            farDistance = std::max(farDistance, static_cast<double>(glm::length(relativePosition) +
                                                                    body.visibleRadius(camera, screenHeight)));
        }

        rlSetClipPlanes(nearDistance, farDistance * 1.1);

        stars_.draw(camera.raylibCamera());
        BeginMode3D(camera.raylibCamera());
        // The shader uses camera-relative coordinates. Use the Sun's actual position for lighting.
        surfaceShader_.setSunPosition(camera.relativeScenePosition(ephemeris_.position(Body::Sun, currentUtc_)));
        surfaceShader_.setShadows(shadowsEnabled_);

        for (const auto& entry : bodies_) {
            const auto& body = *entry;
            if (camera.isVisible(body.positionKm(), body.radiusSceneUnits(), aspectRatio)) {
                body.draw(camera.relativeScenePosition(body.positionKm()));
            }
        }

        // Draw transparent effects after solid bodies so the depth buffer can hide them.
        for (const auto& entry : bodies_) {
            const auto& body = *entry;
            if (camera.isVisible(body.positionKm(), body.visibleRadius(camera, screenHeight), aspectRatio)) {
                body.drawEffects(camera, elapsedSeconds, screenHeight);
            }
        }

        EndMode3D();
    }
} // namespace solar
