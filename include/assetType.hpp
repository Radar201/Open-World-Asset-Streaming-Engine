#pragma once

/**
 * @brief Enum class representing all the different possible asset types that can be used in the engine.
 */
enum class AssetType {
    Mesh,
    Texture,
    Terrain,
    Audio,
    Collision,
    Animation,
    /**
     * @brief Count is a sentinel enumerator to represent the total number of asset types.
     * Not a valid asset type for actual assets but rather used for validation.
     */
    Count
};

/**
 * @brief The number of AssetType values.
 */
inline constexpr int ASSET_TYPE_COUNT = static_cast<int>(AssetType::Count);

/**
 * @brief Checks if the given AssetType is valid.
 * @param type The AssetType to check.
 * @return true if the AssetType is valid, false otherwise.
 */
constexpr bool isValidAssetType(AssetType type) noexcept {
    if (static_cast<int>(type) < 0 || static_cast<int>(type) >= ASSET_TYPE_COUNT) {
        return false;
    }
    return true;
}