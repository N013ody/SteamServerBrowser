#include "core/ServerManager.h"
#include "api/SteamAPI.h"
#include "utils/Logger.h"

ServerManager::ServerManager() {
}

ServerManager::~ServerManager() {
}

bool ServerManager::fetchServerData() {
    SteamAPI steamAPI;
    ServerData data = steamAPI.fetchServerData();

    if (data.revision.empty()) {
        Logger::logError("Failed to fetch server data", "Empty revision");
        return false;
    }

    servers.clear();
    clusteredServers.clear();

    for (const auto& serverPair : data.servers) {
        Server server;
        server.name = serverPair.first;
        server.ipAddresses = serverPair.second;
        servers.push_back(server);
    }

    clusterServers();

    return true;
}

std::vector<Server> ServerManager::getServers() const {
    return servers;
}

std::map<std::string, std::vector<std::string>> ServerManager::getClusteredServers() const {
    return clusteredServers;
}

void ServerManager::clusterServers() {
    std::map<std::string, std::vector<std::string>> clusterDefinitions;
    clusterDefinitions["China"] = {"Perfect", "Hong Kong", "Alibaba", "Tencent"};
    clusterDefinitions["Japan"] = {"Tokyo"};
    clusterDefinitions["Stockholm (Sweden)"] = {"Stockholm"};
    clusterDefinitions["India"] = {"Chennai", "Mumbai"};

    for (const Server& server : servers) {
        bool isClustered = false;

        for (const auto& clusterPair : clusterDefinitions) {
            const std::string& clusterName = clusterPair.first;
            const std::vector<std::string>& keywords = clusterPair.second;

            for (const std::string& keyword : keywords) {
                if (server.name.find(keyword) != std::string::npos) {
                    std::vector<std::string>& clusterIPs = clusteredServers[clusterName];
                    clusterIPs.insert(clusterIPs.end(), server.ipAddresses.begin(), server.ipAddresses.end());
                    isClustered = true;
                    break;
                }
            }
            if (isClustered) break;
        }

        if (!isClustered) {
            clusteredServers[server.name] = server.ipAddresses;
        }
    }
}