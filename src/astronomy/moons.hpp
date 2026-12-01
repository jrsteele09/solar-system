#pragma once

#include "assets.hpp"
#include "ephemeris.hpp"

#include <optional>

namespace solar {
    struct MoonInfo {
        Body id;
        Body planet;
        const char* name;
        Asset texture;
        std::optional<Asset> shapeModel = std::nullopt;
        int maxTextureWidth = 2048;
        std::optional<Asset> cloudCoverTexture = std::nullopt;
    };

    inline constexpr MoonInfo majorMoons[] = {
        {Body::Moon, Body::Earth, "Moon", Asset::MoonTexture, std::nullopt, 0},
        {Body::Phobos, Body::Mars, "Phobos", Asset::PhobosTexture, Asset::PhobosShape},
        {Body::Deimos, Body::Mars, "Deimos", Asset::DeimosTexture, Asset::DeimosShape},
        {Body::Io, Body::Jupiter, "Io", Asset::IoTexture},
        {Body::Europa, Body::Jupiter, "Europa", Asset::EuropaTexture},
        {Body::Ganymede, Body::Jupiter, "Ganymede", Asset::GanymedeTexture},
        {Body::Callisto, Body::Jupiter, "Callisto", Asset::CallistoTexture},
        {Body::Mimas, Body::Saturn, "Mimas", Asset::MimasTexture},
        {Body::Enceladus, Body::Saturn, "Enceladus", Asset::EnceladusTexture},
        {Body::Tethys, Body::Saturn, "Tethys", Asset::TethysTexture},
        {Body::Dione, Body::Saturn, "Dione", Asset::DioneTexture},
        {Body::Rhea, Body::Saturn, "Rhea", Asset::RheaTexture},
        {.id = Body::Titan,
         .planet = Body::Saturn,
         .name = "Titan",
         .texture = Asset::TitanTexture,
         .cloudCoverTexture = Asset::TitanCloudTexture},
        {Body::Iapetus, Body::Saturn, "Iapetus", Asset::IapetusTexture},
        {Body::Miranda, Body::Uranus, "Miranda", Asset::MirandaTexture},
        {Body::Ariel, Body::Uranus, "Ariel", Asset::ArielTexture},
        {Body::Umbriel, Body::Uranus, "Umbriel", Asset::UmbrielTexture},
        {Body::Titania, Body::Uranus, "Titania", Asset::TitaniaTexture},
        {Body::Oberon, Body::Uranus, "Oberon", Asset::OberonTexture},
        {Body::Triton, Body::Neptune, "Triton", Asset::TritonTexture},
        {Body::Charon, Body::Pluto, "Charon", Asset::CharonTexture},
    };

    inline const MoonInfo* moonInfo(Body id) {
        for (const auto& moon : majorMoons)
            if (moon.id == id)
                return &moon;
        return nullptr;
    }
} // namespace solar
