#pragma once
#include <cstdint>
#include <string>
#include <filesystem>
#include "assetType.hpp"

class Asset {
    private:
        std::uint32_t id;
        AssetType type;
        std::string name;
        std::filesystem::path path;
        std::uint64_t size;
        
    public:
        Asset(std::uint32_t id, const AssetType type, const std::string& name, const std::filesystem::path& path, std::uint64_t size);
    
        std::uint32_t getID() const;
        AssetType getType() const; 
        const std::string& getName() const;
        const std::filesystem::path& getPath() const;
        std::uint64_t getSize() const;
};