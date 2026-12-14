#include "asset.hpp"
#include <stdexcept>

/**
 * @brief Constructs an Asset object.
 * @param id The unique identifier for the asset.
 * @param type The type of the asset.
 * @param name The name of the asset.
 * @param path The file path of the asset.
 * @param size The declared size of the asset in bytes.
 */
Asset::Asset(uint32_t id, const AssetType type, const std::string& name, const std::filesystem::path& path, uint64_t size) : id(id) {
    if (!isValidAssetType(type)) {
        throw std::invalid_argument("Invalid AssetType provided");
    }
    else {
        this->type = type;
    }

    if (name.empty()) {
        throw std::invalid_argument("Asset name cannot be empty");
    }
    else {
        this->name = name;
    }

    if (path.empty()) {
        throw std::invalid_argument("Asset path cannot be empty");
    }
    else {
        this->path = path;
    }

    if (size == 0) {
        throw std::invalid_argument("Asset size cannot be zero");
    }
    else {
        this->size = size;
    }
}

/**
 * @brief Returns the unique identifier of the asset.
 * @return The asset's unique identifier.
 */
std::uint32_t Asset::getID() const { return id; }

/**
 * @brief Returns the type of the asset.
 * @return The asset's type.
 */
AssetType Asset::getType() const { return type; }

/**
 * @brief Returns the name of the asset.
 * @return The asset's name.
 */
const std::string& Asset::getName() const { return name; }

/**
 * @brief Returns the file path of the asset.
 * @return The asset's file path.
 */
const std::filesystem::path& Asset::getPath() const { return path; }

/**
 * @brief Returns the size of the asset.
 * @return The asset's size in bytes.
 */
std::uint64_t Asset::getSize() const { return size; }