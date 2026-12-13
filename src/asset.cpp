#include "asset.hpp"

Asset::Asset(uint32_t id, const AssetType type, const std::string& name, const std::string& path, uint32_t size) : id(id), type(type), name(name), path(path), size(size) {}

const uint32_t Asset::getID() const { return id; }

const AssetType Asset::getType() const { return type; }

const std::string Asset::getName() const { return name; }

const std::string Asset::getPath() const { return path; }

const uint64_t Asset::getSize() const { return size; }