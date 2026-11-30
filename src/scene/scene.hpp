#pragma once

#include "assets.hpp"
#include "astronomy/ephemeris.hpp"
#include "camera.hpp"
#include "celestial/celestial_body.hpp"
#include "celestial/star_field.hpp"
#include "shader/sun_glow.hpp"
#include "shader/surface_shader.hpp"

#include <memory>
#include <span>
#include <vector>

namespace solar {
    // Scene owns its bodies, textures and lighting.
    class Scene {
      public:
        Scene(double utcSeconds, double kmPerSceneUnit, const AssetResolver& resolveAsset);

        const CelestialBody& getCelestialBody(Body id) const;
        CelestialBody& getCelestialBody(Body id);

        void update(double utc, double elapsedSeconds);
        void draw(const Camera& camera, float elapsedSeconds) const;
        std::span<const std::unique_ptr<CelestialBody>> bodies() const { return bodies_; }

        bool shadowsEnabled() const { return shadowsEnabled_; }
        void setShadowsEnabled(bool enabled) { shadowsEnabled_ = enabled; }

      private:
        Ephemeris ephemeris_;
        SurfaceShader surfaceShader_;
        SunGlow sunGlow_;
        double currentUtc_ = 0.0;
        std::vector<std::unique_ptr<CelestialBody>> bodies_;
        StarField stars_;
        bool shadowsEnabled_ = true;
    };
} // namespace solar
