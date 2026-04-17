#include "core/ServerManager.h"
#include "core/FirewallController.h"
#include "core/NetworkTester.h"
#include "core/ConfigManager.h"
#include "utils/Logger.h"
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

void displayMenu() {
    std::cout << "\n=== Steam Server Browser ===\n";
    std::cout << "1. Fetch server data\n";
    std::cout << "2. Display servers\n";
    std::cout << "3. Ping servers\n";
    std::cout << "4. Block server\n";
    std::cout << "5. Unblock server\n";
    std::cout << "6. Save preset\n";
    std::cout << "7. Load preset\n";
    std::cout << "8. Exit\n";
    std::cout << "Enter your choice: ";
}

struct PingResult {
    std::string serverName;
    std::string ipAddress;
    int pingTime;
};

int main() {
    Logger::log("Starting Steam Server Browser");
    
    ServerManager serverManager;
    FirewallController firewallController;
    NetworkTester networkTester;
    ConfigManager configManager;
    
    int choice;
    
    do {
        displayMenu();
        std::cin >> choice;
        
        switch (choice) {
            case 1: {
                Logger::log("Fetching server data...");
                if (serverManager.fetchServerData()) {
                    Logger::log("Server data fetched successfully");
                } else {
                    Logger::log("Failed to fetch server data");
                }
                break;
            }
            case 2: {
                auto servers = serverManager.getServers();
                std::cout << "\n=== Servers ===\n";
                for (const auto& server : servers) {
                    std::cout << server.name << std::endl;
                    for (const auto& ip : server.ipAddresses) {
                        std::cout << "  - " << ip << std::endl;
                    }
                }
                break;
            }
            case 3: {
                auto servers = serverManager.getServers();
                std::vector<PingResult> pingResults;
                
                std::cout << "\n=== Ping Results ===\n";
                std::cout << "Pinging " << servers.size() << " servers...\n";
                
                int totalServers = 0;
                for (const auto& server : servers) {
                    totalServers += server.ipAddresses.size();
                }
                
                int currentServer = 0;
                for (const auto& server : servers) {
                    for (const auto& ip : server.ipAddresses) {
                        currentServer++;
                        std::cout << "Pinging " << currentServer << "/" << totalServers << ": " << server.name << " - " << ip << "...\r";
                        std::cout.flush();
                        
                        int pingTime = networkTester.pingServer(ip, 1000);
                        PingResult result;
                        result.serverName = server.name;
                        result.ipAddress = ip;
                        result.pingTime = pingTime;
                        pingResults.push_back(result);
                    }
                }
                
                std::cout << "\n\n";
                
                std::sort(pingResults.begin(), pingResults.end(), [](const PingResult& a, const PingResult& b) {
                    if (a.pingTime >= 0 && b.pingTime >= 0) {
                        return a.pingTime < b.pingTime;
                    }
                    return a.pingTime >= 0;
                });
                
                for (const auto& result : pingResults) {
                    std::cout << result.serverName << std::endl;
                    if (result.pingTime >= 0) {
                        std::cout << "  - " << result.ipAddress << ": " << result.pingTime << "ms" << std::endl;
                    } else {
                        std::cout << "  - " << result.ipAddress << ": Failed" << std::endl;
                    }
                }
                break;
            }
            case 4: {
                std::string serverName, ipAddress;
                std::cout << "Enter server name: ";
                std::cin.ignore();
                std::getline(std::cin, serverName);
                std::cout << "Enter IP address: ";
                std::getline(std::cin, ipAddress);
                
                if (firewallController.blockServer(serverName, ipAddress)) {
                    Logger::log("Server blocked successfully");
                } else {
                    Logger::log("Failed to block server");
                }
                break;
            }
            case 5: {
                std::string serverName;
                std::cout << "Enter server name: ";
                std::cin.ignore();
                std::getline(std::cin, serverName);
                
                if (firewallController.unblockServer(serverName)) {
                    Logger::log("Server unblocked successfully");
                } else {
                    Logger::log("Failed to unblock server");
                }
                break;
            }
            case 6: {
                std::string presetName;
                std::cout << "Enter preset name: ";
                std::cin.ignore();
                std::getline(std::cin, presetName);
                
                ServerSelection selection;
                // 这里需要实现选择服务器的逻辑
                
                if (configManager.savePreset(presetName, selection)) {
                    Logger::log("Preset saved successfully");
                } else {
                    Logger::log("Failed to save preset");
                }
                break;
            }
            case 7: {
                std::string presetName;
                std::cout << "Enter preset name: ";
                std::cin.ignore();
                std::getline(std::cin, presetName);
                
                auto selection = configManager.loadPreset(presetName);
                Logger::log("Preset loaded successfully");
                // 这里需要实现应用预设的逻辑
                break;
            }
            case 8:
                Logger::log("Exiting...");
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }
    } while (choice != 8);
    
    return 0;
}