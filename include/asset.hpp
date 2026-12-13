#include <cstdint>
#include <string>
#include "assetType.hpp"

class Asset {
    private:
        const uint32_t id;
        const AssetType type;
        const std::string name;
        const std::string path;
        const uint64_t size;
        
    public:
        Asset(uint32_t id, const AssetType type, const std::string& name, const std::string& path, uint32_t size) : id(id), type(type), name(name), path(path), size(size) {}
    
        const uint32_t getID() const;
        const AssetType getType() const; 
        const std::string getName() const;
        const std::string getPath() const;
        const uint64_t getSize() const;
};