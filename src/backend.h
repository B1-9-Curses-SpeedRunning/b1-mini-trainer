#pragma once
#include "client.h"
#include <filesystem>
#include <array>

class ModBackend {
public:
    explicit ModBackend(const std::filesystem::path& directory) : directory(directory) {}
    bool checkFiles(bool create) const;
    void restoreFiles() const;
    bool toggle(Action action, bool on, const std::array<int, 4>& values) const;
    bool setStaff(int value) const;
    void setHealth(int current, int limit) const;
    void speed() const;

private:
    const std::filesystem::path directory;
    std::filesystem::path findMarker(int index, bool create = false) const;
    bool renameMarker(int index, int value) const;
};
