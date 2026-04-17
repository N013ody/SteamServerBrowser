#ifndef FIREWALLCONTROLLER_H
#define FIREWALLCONTROLLER_H

#include <string>
#include <vector>

struct FirewallRule {
    std::string name;
    std::string ipAddress;
    bool isBlocked;
};

class FirewallController {
public:
    FirewallController();
    ~FirewallController();
    
    bool blockServer(const std::string& serverName, const std::string& ipAddress);
    bool unblockServer(const std::string& serverName);
    std::vector<FirewallRule> getCurrentRules();
    bool isServerBlocked(const std::string& serverName);
    
private:
    std::string netshPath;
    
    bool executeNetshCommand(const std::string& command);
    std::string generateRuleName(const std::string& serverName);
};

#endif // FIREWALLCONTROLLER_H
