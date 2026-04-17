#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <string>
#include <vector>
#include <map>

struct ServerSelection {
    std::vector<std::string> blockedServers;
    std::vector<std::string> allowedServers;
};

class ConfigManager {
public:
    ConfigManager();
    ~ConfigManager();
    
    bool savePreset(const std::string& presetName, const ServerSelection& selection);
    ServerSelection loadPreset(const std::string& presetName);
    bool deletePreset(const std::string& presetName);
    std::vector<std::string> getPresetNames();
    
private:
    std::string configPath;
    
    std::map<std::string, ServerSelection> loadPresets();
    void savePresets(const std::map<std::string, ServerSelection>& presets);
};

#endif // CONFIGMANAGER_H
