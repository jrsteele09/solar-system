#pragma once

#include <filesystem>
#include <functional>
#include <string>

namespace solar {
    enum class Asset {
        PlanetaryConstants,
        SatelliteEphemeris,
        PlanetaryEphemeris,
        StarCatalogue,
        EarthTexture,
        EarthNightTexture,
        MercuryTexture,
        VenusTexture,
        MarsTexture,
        JupiterTexture,
        SaturnTexture,
        UranusTexture,
        NeptuneTexture,
        PlutoTexture,
        SaturnRingTexture,
        UiFont,
        SurfaceVertexShader,
        SurfaceFragmentShader,
        SunGlowShader,
        MoonTexture,
        PhobosTexture,
        PhobosShape,
        DeimosTexture,
        DeimosShape,
        IoTexture,
        EuropaTexture,
        GanymedeTexture,
        CallistoTexture,
        MimasTexture,
        EnceladusTexture,
        TethysTexture,
        DioneTexture,
        RheaTexture,
        TitanTexture,
        TitanCloudTexture,
        IapetusTexture,
        MirandaTexture,
        ArielTexture,
        UmbrielTexture,
        TitaniaTexture,
        OberonTexture,
        TritonTexture,
        CharonTexture,
    };

    // Resolve an asset to a file path for the application's loaders.
    using AssetResolver = std::function<std::string(Asset)>;

    AssetResolver assetsFromDirectory(std::filesystem::path directory);
} // namespace solar
