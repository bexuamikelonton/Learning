#include "database/SearchEngine.h"

#include <algorithm>
#include <tuple>

std::optional<Vehicle> SearchEngine::findParked(const std::string& plate) const {
    const std::string key = normalizePlate(plate);
    for (const Vehicle& v : repo_.getAll())
        if (v.isParked() && normalizePlate(v.plate) == key) return v;
    return std::nullopt;
}

std::vector<Vehicle> SearchEngine::findHistory(const std::string& plate) const {
    const std::string key = normalizePlate(plate);
    std::vector<Vehicle> out;
    for (const Vehicle& v : repo_.getAll())
        if (normalizePlate(v.plate) == key) out.push_back(v);
    return out;
}

std::vector<Vehicle> SearchEngine::listParked() const {
    std::vector<Vehicle> out;
    for (const Vehicle& v : repo_.getAll())
        if (v.isParked()) out.push_back(v);
    return out;
}

std::vector<Vehicle> SearchEngine::listDeparted() const {
    std::vector<Vehicle> out;
    for (const Vehicle& v : repo_.getAll())
        if (!v.isParked()) out.push_back(v);
    return out;
}