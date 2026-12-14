#pragma once

enum class AssetType {
    Mesh,
    Texture,
    Terrain,
    Audio,
    Collision,
    Animation
};

int count = static_cast<int>(AssetType::Animation) + 1;

constexpr bool isValidAssetType(AssetType type) noexcept {
    if (static_cast<int>(type) < 0 || static_cast<int>(type) >= count) {
        return false;
    }
    return true;
}