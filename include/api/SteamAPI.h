#ifndef STEAMAPI_H
#define STEAMAPI_H

#include <string>
#include <vector>
#include <map>

struct ServerData {
    std::string revision;
    std::map<std::string, std::vector<std::string>> servers;
};

class SteamAPI {
public:
    SteamAPI();
    ~SteamAPI();
    
    ServerData fetchServerData();
    bool updateServerList();
    
private:
    std::string apiUrl;
    
    std::map<std::string, std::vector<std::string>> parseJSON(const std::string& jsonData);
    std::string sendHTTPRequest(const std::string& url);
};

#endif // STEAMAPI_H
