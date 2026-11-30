#include "assets.hpp"

#include <stdexcept>
#include <utility>

namespace solar {
    static const char* relativePath(Asset asset) {
        switch (asset) {
        case Asset::PlanetaryConstants:
            return "kernels/pck00011.tpc";
        case Asset::SatelliteEphemeris:
            return "kernels/cg_1950_2050_v03.bsp";
        case Asset::PlanetaryEphemeris:
            return "kernels/de442s.bsp";
        case Asset::StarCatalogue:
            return "stars/hip_main.dat";
        case Asset::EarthTexture:
            return "textures/8k_earth_daymap.jpg";
        case Asset::EarthNightTexture:
            return "textures/earth_night.jpg";
        case Asset::MercuryTexture:
            return "textures/8k_mercury.jpg";
        case Asset::VenusTexture:
            return "textures/4k_venus_atmosphere.jpg";
        case Asset::MarsTexture:
            return "textures/8k_mars.jpg";
        case Asset::JupiterTexture:
            return "textures/8k_jupiter.jpg";
        case Asset::SaturnTexture:
            return "textures/8k_saturn.jpg";
        case Asset::UranusTexture:
            return "textures/uranus.jpg";
        case Asset::NeptuneTexture:
            return "textures/neptune.jpg";
        case Asset::PlutoTexture:
            return "textures/pluto_nasa.jpg";
        case Asset::SaturnRingTexture:
            return "textures/8k_saturn_ring_alpha.png";
        case Asset::UiFont:
            return "fonts/Lato-Regular.ttf";
        case Asset::SurfaceVertexShader:
            return "shaders/surface_shader.vs";
        case Asset::SurfaceFragmentShader:
            return "shaders/surface_shader.fs";
        case Asset::SunGlowShader:
            return "shaders/sun_glow.fs";
        case Asset::MoonTexture:
            return "textures/8k_moon.jpg";
        case Asset::PhobosTexture:
            return "moons/phobos.jpg";
        case Asset::PhobosShape:
            return "moons/phobos.obj";
        case Asset::DeimosTexture:
            return "moons/deimos.jpg";
        case Asset::DeimosShape:
            return "moons/deimos.obj";
        case Asset::IoTexture:
            return "moons/io.png";
        case Asset::EuropaTexture:
            return "moons/europa.jpg";
        case Asset::GanymedeTexture:
            return "moons/ganymede.jpg";
        case Asset::CallistoTexture:
            return "moons/callisto.jpg";
        case Asset::MimasTexture:
            return "moons/mimas.jpg";
        case Asset::EnceladusTexture:
            return "moons/enceladus.jpg";
        case Asset::TethysTexture:
            return "moons/tethys.jpg";
        case Asset::DioneTexture:
            return "moons/dione.jpg";
        case Asset::RheaTexture:
            return "moons/rhea.jpg";
        case Asset::TitanTexture:
            return "moons/titan.png";
        case Asset::TitanCloudTexture:
            return "moons/titan-clouds.jpg";
        case Asset::IapetusTexture:
            return "moons/iapetus.jpg";
        case Asset::MirandaTexture:
            return "moons/miranda.jpg";
        case Asset::ArielTexture:
            return "moons/ariel.jpg";
        case Asset::UmbrielTexture:
            return "moons/umbriel.jpg";
        case Asset::TitaniaTexture:
            return "moons/titania.jpg";
        case Asset::OberonTexture:
            return "moons/oberon.jpg";
        case Asset::TritonTexture:
            return "moons/triton.jpg";
        case Asset::CharonTexture:
            return "moons/charon.jpg";
        }
        throw std::invalid_argument{"Unknown asset"};
    }

    AssetResolver assetsFromDirectory(std::filesystem::path directory) {
        return [directory = std::move(directory)](Asset asset) { return (directory / relativePath(asset)).string(); };
    }
} // namespace solar
