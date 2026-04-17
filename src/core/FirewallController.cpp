#include "core/FirewallController.h"
#include "utils/Logger.h"
#include <iostream>
#include <cstdlib>
#include <string>
#include <vector>
#include <sstream>

FirewallController::FirewallController() {
    // 获取 netsh.exe 路径
    netshPath = "netsh.exe";
}

FirewallController::~FirewallController() {
}

bool FirewallController::blockServer(const std::string& serverName, const std::string& ipAddress) {
    std::string ruleName = generateRuleName(serverName);
    std::string command = "advfirewall firewall add rule name=\"CS2ServerPicker_" + ruleName + "\" dir=out action=block protocol=ANY remoteip=\"" + ipAddress + "\"";
    
    return executeNetshCommand(command);
}

bool FirewallController::unblockServer(const std::string& serverName) {
    std::string ruleName = generateRuleName(serverName);
    std::string command = "advfirewall firewall delete rule name=\"CS2ServerPicker_" + ruleName + "\"";
    
    return executeNetshCommand(command);
}

std::vector<FirewallRule> FirewallController::getCurrentRules() {
    std::vector<FirewallRule> rules;
    std::string command = "advfirewall firewall show rule name=all";
    
    // 执行命令并解析结果
    // 注意：这里需要实现命令执行和解析逻辑
    
    return rules;
}

bool FirewallController::isServerBlocked(const std::string& serverName) {
    std::string ruleName = generateRuleName(serverName);
    std::string command = "advfirewall firewall show rule name=\"CS2ServerPicker_" + ruleName + "\"";
    
    // 执行命令并检查结果
    // 注意：这里需要实现命令执行和结果检查逻辑
    
    return false;
}

bool FirewallController::executeNetshCommand(const std::string& command) {
    std::string fullCommand = netshPath + " " + command;
    
    Logger::log("Executing: " + fullCommand);
    
    int result = system(fullCommand.c_str());
    
    if (result != 0) {
        Logger::logError("Command execution failed", std::to_string(result));
        return false;
    }
    
    return true;
}

std::string FirewallController::generateRuleName(const std::string& serverName) {
    std::string ruleName = serverName;
    // 移除空格
    ruleName.erase(std::remove(ruleName.begin(), ruleName.end(), ' '), ruleName.end());
    return ruleName;
}
