#ifndef LUA_ENGINE_H
#define LUA_ENGINE_H

#include <lua.hpp>

#include <string>
#include <unordered_map>

class LuaEngine {
public:
    LuaEngine();
    ~LuaEngine();

    LuaEngine(const LuaEngine&) = delete;
    LuaEngine& operator=(const LuaEngine&) = delete;

    bool isInitialized() const;

    bool loadEnemyExtension(
        const std::string& id,
        const std::string& path,
        std::string& name,
        int& health
    );

    bool reloadEnemyExtension(const std::string& id, const std::string& path);

    bool callEnemyAttack(
        const std::string& id,
        int playerHealth,
        int& damage
    );

private:
    lua_State* state_;
    std::unordered_map<std::string, int> extensionRefs_;

    bool executeExtension(const std::string& path, int& tableRef);
    bool readEnemyDefinition(int tableRef, std::string& name, int& health);
};

#endif
