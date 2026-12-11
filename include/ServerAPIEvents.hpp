#pragma once

// std
#include <string>
#include <utility>

#include <map>

// geode
#include <Geode/loader/Mod.hpp>
#include <Geode/loader/EventExport.hpp>
#include <Geode/utils/StringMap.hpp>

#ifdef MY_MOD_ID
#undef MY_MOD_ID
#endif

#define MY_MOD_ID "km7dev.server_api"

struct ServerUpdatingEvent : ::geode::Event<ServerUpdatingEvent, bool(const ::geode::Mod*, const ::std::string&)> {
  using Event::Event;
};

// thx prevter for the help

namespace ServerAPIEvents {

/// @brief Represents server information
struct Server {
    /// @brief Handle for server info
    int id;
    /// @brief URL of the server (duh)
    ::std::string url;
    /// @brief ServerAPI will use the server with the highest priority for GD's online features
    int priority;
};

// алиас: map с запятыми нельзя передавать прямо в макрос
using ServerRegistry = ::std::map<int, ::std::pair<::std::string, int>>;

// макрос: (возвращаемый тип, имя, (параметры), (вызов))

/// @brief Gets copy of the server currently in use by ServerAPI
GEODE_EVENT_EXPORT(Server, getCurrentServer, (), ());

/// @brief Gets copy of server information from its ID
GEODE_EVENT_EXPORT(Server, getServerById, (int id), (id));

/// @brief Registers a server for ServerAPI to use
GEODE_EVENT_EXPORT(Server, registerServer, (::std::string url, int priority, ::geode::Mod* sender), (::std::move(url), priority, sender));

// удобные перегрузки со значениями по умолчанию (как было в старом хедере)
inline Server registerServer(::std::string url) {
    return registerServer(::std::move(url), 0, ::geode::Mod::get());
}
inline Server registerServer(::std::string url, int priority) {
    return registerServer(::std::move(url), priority, ::geode::Mod::get());
}

/// @brief Updates an existing server
GEODE_EVENT_EXPORT(void, updateServer, (int id, ::std::string url, int priority, ::geode::Mod* sender), (id, ::std::move(url), priority, sender));

/// @brief Updates an existing server (по структуре Server)
inline void updateServer(Server server, ::geode::Mod* sender = ::geode::Mod::get()) {
    updateServer(server.id, ::std::move(server.url), server.priority, sender);
}

/// @brief Updates an existing server without updating its priority
inline void updateServer(int id, ::std::string url, ::geode::Mod* sender = ::geode::Mod::get()) {
    updateServer(id, ::std::move(url), 0, sender);
}

/// @brief Updates an existing server without updating its URL
inline void updateServer(int id, int priority, ::geode::Mod* sender = ::geode::Mod::get()) {
    updateServer(id, "", priority, sender);
}

/// @brief Removes a server from the registry
GEODE_EVENT_EXPORT(void, removeServer, (int id, ::geode::Mod* sender), (id, sender));
inline void removeServer(int id) {
    removeServer(id, ::geode::Mod::get());
}

/// @brief Gets the base (https) URL for built-in servers
GEODE_EVENT_EXPORT(::std::string, getBaseUrl, (), ());

/// @brief Gets the secondary (http) URL for built-in servers
GEODE_EVENT_EXPORT(::std::string, getSecondaryUrl, (), ());

/// @brief Gets a copy the entire registry of servers
GEODE_EVENT_EXPORT(ServerRegistry, getRegisteredServers, (), ());

} // namespace ServerAPIEvents

namespace ServerAPITrust {

enum class TrustLevel {
    Untrusted = 0, Trusted, HighlyTrusted
};

/// @brief Gets a map of mod IDs to their TrustLevel
GEODE_EVENT_EXPORT(::geode::utils::StringMap<TrustLevel>, getTrustedMods, (), ());

inline TrustLevel trustLevelFor(::geode::ZStringView modID) {
    auto trustedMods = getTrustedMods();
    auto it = trustedMods.find(modID);
    if (it == trustedMods.end()) {
        return TrustLevel::Untrusted;
    }
    return it->second;
}

inline TrustLevel trustLevelFor(::geode::Mod* mod) {
    return trustLevelFor(mod->getID());
}

inline bool isHighlyTrusted(::geode::ZStringView modID) {
    auto trustedMods = getTrustedMods();
    auto it = trustedMods.find(modID);
    if (it == trustedMods.end()) {
        return false;
    }
    return it->second == TrustLevel::HighlyTrusted;
}

inline bool isHighlyTrusted(::geode::Mod* mod) {
    return isHighlyTrusted(mod->getID());
}

inline bool isTrusted(::geode::ZStringView modID) {
    auto trustedMods = getTrustedMods();
    auto it = trustedMods.find(modID);
    if (it == trustedMods.end()) {
        return false;
    }
    return it->second >= TrustLevel::Trusted;
}

inline bool isTrusted(::geode::Mod* mod) {
    return isTrusted(mod->getID());
}

} // namespace ServerAPITrust

#undef MY_MOD_ID
