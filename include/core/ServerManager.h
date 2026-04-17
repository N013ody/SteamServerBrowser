#ifndef SERVERMANAGER_H
#define SERVERMANAGER_H

#include <string>
#include <vector>
#include <map>

struct Server {
    std::string name;
    std::vector<std::string> ipAddresses;
};

class ServerManager {
public:
    ServerManager();
    ~ServerManager();
    
    bool fetchServerData();
    std::vector<Server> getServers() const;
    std::map<std::string, std::vector<std::string>> getClusteredServers() const;
    
private:
    std::vector<Server> servers;
    std::map<std::string, std::vector<std::string>> clusteredServers;
    
    void clusterServers();
};

#endif // SERVERMANAGER_H
