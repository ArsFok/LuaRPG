#include "extensions/LuaEngine.h"

#include <iostream>

LuaEngine::LuaEngine()
    : state_(luaL_newstate()) {
    if (state_ != nullptr) {
        luaL_openlibs(state_);
        std::cout << "[LUA] Lua 5.4 initialized.\n";
    } else {
        std::cerr << "[LUA] Failed to create Lua state.\n";
    }
}

LuaEngine::~LuaEngine() {
    if (state_ != nullptr) {
        for (const auto& entry : extensionRefs_) {
            luaL_unref(state_, LUA_REGISTRYINDEX, entry.second);
        }
        lua_close(state_);
        std::cout << "[LUA] Lua state closed.\n";
    }
}

bool LuaEngine::isInitialized() const {
    return state_ != nullptr;
}

bool LuaEngine::executeExtension(const std::string& path, int& tableRef) {
    if (!isInitialized()) {
        return false;
    }

    if (luaL_loadfile(state_, path.c_str()) != LUA_OK ||
        lua_pcall(state_, 0, 1, 0) != LUA_OK) {
        const char* error = lua_tostring(state_, -1);
        std::cerr << "[LUA] Extension error: "
                  << (error ? error : "unknown error") << '\n';
        lua_pop(state_, 1);
        return false;
    }

    if (!lua_istable(state_, -1)) {
        std::cerr << "[LUA] Extension must return a table: " << path << '\n';
        lua_pop(state_, 1);
        return false;
    }

    tableRef = luaL_ref(state_, LUA_REGISTRYINDEX);
    return true;
}

bool LuaEngine::readEnemyDefinition(
    int tableRef,
    std::string& name,
    int& health
) {
    lua_rawgeti(state_, LUA_REGISTRYINDEX, tableRef);

    lua_getfield(state_, -1, "name");
    const bool validName = lua_isstring(state_, -1);
    if (validName) {
        const char* rawName = lua_tostring(state_, -1);
        name = rawName ? rawName : "";
    }
    lua_pop(state_, 1);

    lua_getfield(state_, -1, "health");
    const bool validHealth = lua_isinteger(state_, -1);
    if (validHealth) {
        health = static_cast<int>(lua_tointeger(state_, -1));
    }
    lua_pop(state_, 1);

    lua_getfield(state_, -1, "attack");
    const bool validAttack = lua_isfunction(state_, -1);
    lua_pop(state_, 2);

    return validName && !name.empty() && validHealth && health > 0 && validAttack;
}

bool LuaEngine::loadEnemyExtension(
    const std::string& id,
    const std::string& path,
    std::string& name,
    int& health
) {
    int newRef = LUA_NOREF;
    if (!executeExtension(path, newRef)) {
        return false;
    }

    if (!readEnemyDefinition(newRef, name, health)) {
        std::cerr << "[LUA] Invalid enemy extension interface: " << path << '\n';
        luaL_unref(state_, LUA_REGISTRYINDEX, newRef);
        return false;
    }

    auto existing = extensionRefs_.find(id);
    if (existing != extensionRefs_.end()) {
        luaL_unref(state_, LUA_REGISTRYINDEX, existing->second);
    }
    extensionRefs_[id] = newRef;
    return true;
}

bool LuaEngine::reloadEnemyExtension(const std::string& id, const std::string& path) {
    int newRef = LUA_NOREF;
    if (!executeExtension(path, newRef)) {
        return false;
    }

    std::string ignoredName;
    int ignoredHealth = 0;
    if (!readEnemyDefinition(newRef, ignoredName, ignoredHealth)) {
        std::cerr << "[LUA] Reloaded extension has an invalid interface: " << path << '\n';
        luaL_unref(state_, LUA_REGISTRYINDEX, newRef);
        return false;
    }

    auto existing = extensionRefs_.find(id);
    if (existing != extensionRefs_.end()) {
        luaL_unref(state_, LUA_REGISTRYINDEX, existing->second);
    }
    extensionRefs_[id] = newRef;
    return true;
}

bool LuaEngine::callEnemyAttack(
    const std::string& id,
    int playerHealth,
    int& damage
) {
    if (!isInitialized()) {
        return false;
    }

    const auto found = extensionRefs_.find(id);
    if (found == extensionRefs_.end()) {
        std::cerr << "[LUA] Extension is not loaded: " << id << '\n';
        return false;
    }

    lua_rawgeti(state_, LUA_REGISTRYINDEX, found->second);
    lua_getfield(state_, -1, "attack");
    lua_remove(state_, -2);

    if (!lua_isfunction(state_, -1)) {
        std::cerr << "[LUA] attack is not a function in extension: " << id << '\n';
        lua_pop(state_, 1);
        return false;
    }

    lua_pushinteger(state_, playerHealth);
    if (lua_pcall(state_, 1, 1, 0) != LUA_OK) {
        const char* error = lua_tostring(state_, -1);
        std::cerr << "[LUA] attack failed: "
                  << (error ? error : "unknown error") << '\n';
        lua_pop(state_, 1);
        return false;
    }

    if (!lua_isinteger(state_, -1)) {
        std::cerr << "[LUA] attack must return an integer: " << id << '\n';
        lua_pop(state_, 1);
        return false;
    }

    damage = static_cast<int>(lua_tointeger(state_, -1));
    lua_pop(state_, 1);
    return true;
}
