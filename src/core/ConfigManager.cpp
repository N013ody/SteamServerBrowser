#include "core/ConfigManager.h"
#include "utils/Logger.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

ConfigManager::ConfigManager() {
    // 设置配置文件路径
    configPath = "presets.json";
}

ConfigManager::~ConfigManager() {
}

bool ConfigManager::savePreset(const std::string& presetName, const ServerSelection& selection) {
    try {
        auto presets = loadPresets();
        presets[presetName] = selection;
        savePresets(presets);
        return true;
    } catch (const std::exception& e) {
        Logger::logError("Failed to save preset", e.what());
        return false;
    }
}

ServerSelection ConfigManager::loadPreset(const std::string& presetName) {
    try {
        auto presets = loadPresets();
        if (presets.find(presetName) != presets.end()) {
            return presets[presetName];
        }
    } catch (const std::exception& e) {
        Logger::logError("Failed to load preset", e.what());
    }
    
    return ServerSelection();
}

bool ConfigManager::deletePreset(const std::string& presetName) {
    try {
        auto presets = loadPresets();
        if (presets.erase(presetName) > 0) {
            savePresets(presets);
            return true;
        }
    } catch (const std::exception& e) {
        Logger::logError("Failed to delete preset", e.what());
    }
    
    return false;
}

std::vector<std::string> ConfigManager::getPresetNames() {
    std::vector<std::string> names;
    try {
        auto presets = loadPresets();
        for (const auto& [name, _] : presets) {
            names.push_back(name);
        }
    } catch (const std::exception& e) {
        Logger::logError("Failed to get preset names", e.what());
    }
    
    return names;
}

std::map<std::string, ServerSelection> ConfigManager::loadPresets() {
    std::map<std::string, ServerSelection> presets;
    
    std::ifstream file(configPath);
    if (!file.is_open()) {
        return presets;
    }
    
    // 这里需要实现 JSON 解析逻辑
    // 暂时返回空映射
    
    file.close();
    return presets;
}

void ConfigManager::savePresets(const std::map<std::string, ServerSelection>& presets) {
    std::ofstream file(configPath);
    if (!file.is_open()) {
        Logger::logError("Failed to open config file", configPath);
        return;
    }
    
    // 这里需要实现 JSON 序列化逻辑
    // 暂时写入空对象
    file << "{}";
    
    file.close();
}
