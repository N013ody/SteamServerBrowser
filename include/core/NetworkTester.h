#ifndef NETWORKTESTER_H
#define NETWORKTESTER_H

#include <string>
#include <map>
#include <vector>

class NetworkTester {
public:
    NetworkTester();
    ~NetworkTester();
    
    int pingServer(const std::string& ipAddress, int timeout = 1000);
    std::map<std::string, int> pingMultipleServers(const std::vector<std::string>& servers);
    
private:
    bool isIPv4(const std::string& address);
    bool isIPv6(const std::string& address);
};

#endif // NETWORKTESTER_H
