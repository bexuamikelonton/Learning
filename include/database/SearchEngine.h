#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "config.h"
#include "database/VehicleRepository.h"

struct FuzzyMatch {
    Vehicle vehicle;
    int distance;     // wrong + missing + extra characters
    int ocrPenalty;   // tie-breaker: lower = more like a camera mistake
};

struct ParkingStats {
    int parkedMotorbikes = 0;
    int parkedCars = 0;
    int freeSlots = 0;
    int entriesToday = 0;
    int exitsToday = 0;
    long long revenueToday = 0;
};

class SearchEngine {
public:
    explicit SearchEngine(const VehicleRepository& repo) : repo_(repo) {}

    // exact search
    std::optional<Vehicle> findParked(const std::string& plate) const;
    std::vector<Vehicle> findHistory(const std::string& plate) const;
    std::vector<Vehicle> listParked() const;
    std::vector<Vehicle> listDeparted() const;

    // fuzzy search (parked vehicles only)
    std::vector<FuzzyMatch> fuzzySearch(const std::string& query,
                                        int maxDistance = 2,
                                        std::size_t limit = 5) const;

    // statistics for one day, date = "YYYY-MM-DD"
    ParkingStats stats(const std::string& date, int capacity = MAX_CAPACITY) const;

    static int levenshtein(const std::string& a, const std::string& b);

private:
    const VehicleRepository& repo_;
};