#include "database/VehicleRepository.h"

#include <algorithm>
#include <cmath>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

VehicleRepository::VehicleRepository(const std::string& filePath)
    : dataFile_(filePath) {
    loadFromFile();
}

bool VehicleRepository::addVehicle(const std::string& plate, VehicleType type) {
    if (plate.empty()) {
        return false;
    }

    // Kiểm tra bãi đã đầy chưa
    if (getCurrentCount() >= config::MAX_CAPACITY) {
        return false;
    }

    // Kiểm tra xe có đang ở trong bãi không (tránh xe vào 2 lần khi chưa ra)
    for (const auto& v : vehicles_) {
        if (v.licensePlate == plate && v.status == ParkingStatus::IN_PARKING) {
            return false;
        }
    }

    Vehicle newVehicle;
    newVehicle.licensePlate = plate;
    newVehicle.type = type;
    newVehicle.checkInTime = std::time(nullptr);
    newVehicle.checkOutTime = 0;
    newVehicle.status = ParkingStatus::IN_PARKING;
    newVehicle.fee = 0.0;

    vehicles_.push_back(newVehicle);
    saveToFile();
    return true;
}

bool VehicleRepository::checkoutVehicle(const std::string& plate, double& outFee) {
    for (auto& v : vehicles_) {
        if (v.licensePlate == plate && v.status == ParkingStatus::IN_PARKING) {
            std::time_t now = std::time(nullptr);
            v.checkOutTime = now;
            v.status = ParkingStatus::EXITED;
            v.fee = calculateFee(v.type, v.checkInTime, v.checkOutTime);

            outFee = v.fee;
            saveToFile();
            return true;
        }
    }

    return false;
}

bool VehicleRepository::removeVehicle(const std::string& plate) {
    // Xóa các bản ghi có biển số khớp
    auto it = std::remove_if(
        vehicles_.begin(),
        vehicles_.end(),
        [&plate](const Vehicle& v) { return v.licensePlate == plate; }
    );

    if (it == vehicles_.end()) {
        return false;
    }

    vehicles_.erase(it, vehicles_.end());
    saveToFile();
    return true;
}

const std::vector<Vehicle>& VehicleRepository::getAllVehicles() const {
    return vehicles_;
}

int VehicleRepository::getCurrentCount() const {
    int count = 0;
    for (const auto& v : vehicles_) {
        if (v.status == ParkingStatus::IN_PARKING) {
            ++count;
        }
    }
    return count;
}

void VehicleRepository::loadFromFile() {
    vehicles_.clear();

    std::ifstream file(dataFile_);
    if (!file.is_open()) {
        // An toàn nếu file chưa tồn tại (sẽ được tạo khi gọi saveToFile)
        return;
    }

    std::string line;
    // Bỏ qua dòng header đầu file
    if (!std::getline(file, line)) {
        return;
    }

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        // Xử lý ký tự '\r' thừa nếu file được lưu theo chuẩn CRLF trên Windows
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::stringstream ss(line);
        std::string plate, typeStr, inTimeStr, outTimeStr, statusStr, feeStr;

        if (!std::getline(ss, plate, ',') ||
            !std::getline(ss, typeStr, ',') ||
            !std::getline(ss, inTimeStr, ',') ||
            !std::getline(ss, outTimeStr, ',') ||
            !std::getline(ss, statusStr, ',') ||
            !std::getline(ss, feeStr, ',')) {
            continue;
        }

        try {
            Vehicle v;
            v.licensePlate = plate;
            v.type = stringToType(typeStr);
            v.checkInTime = static_cast<std::time_t>(std::stoll(inTimeStr));
            v.checkOutTime = static_cast<std::time_t>(std::stoll(outTimeStr));
            v.status = stringToStatus(statusStr);
            v.fee = std::stod(feeStr);
            vehicles_.push_back(v);
        } catch (const std::exception&) {
            // Bỏ qua dòng bị lỗi định dạng
            continue;
        }
    }
}

void VehicleRepository::saveToFile() const {
    namespace fs = std::filesystem;

    // Tự động tạo thư mục cha (ví dụ: "data/") nếu chưa tồn tại
    fs::path path(dataFile_);
    if (path.has_parent_path()) {
        std::error_code ec;
        fs::create_directories(path.parent_path(), ec);
    }

    std::ofstream file(dataFile_, std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "Khong the mo file de ghi: " << dataFile_ << '\n';
        return;
    }

    // Ghi dòng header
    file << "licensePlate,type,checkInTime,checkOutTime,status,fee\n";

    // Ghi từng bản ghi xe
    for (const auto& v : vehicles_) {
        file << v.licensePlate << ','
             << typeToString(v.type) << ','
             << static_cast<long long>(v.checkInTime) << ','
             << static_cast<long long>(v.checkOutTime) << ','
             << statusToString(v.status) << ','
             << v.fee << '\n';
    }
}

double VehicleRepository::calculateFee(VehicleType type, std::time_t checkIn, std::time_t checkOut) {
    double seconds = std::difftime(checkOut, checkIn);
    long long hours = 1;

    if (seconds > 0) {
        hours = static_cast<long long>(std::ceil(seconds / 3600.0));
        if (hours < 1) {
            hours = 1;
        }
    }

    double rate = (type == VehicleType::CAR)
                      ? config::CAR_RATE_PER_HOUR
                      : config::MOTORBIKE_RATE_PER_HOUR;

    return static_cast<double>(hours) * rate;
}

std::string VehicleRepository::typeToString(VehicleType type) {
    return (type == VehicleType::CAR) ? "CAR" : "MOTORBIKE";
}

VehicleType VehicleRepository::stringToType(const std::string& str) {
    return (str == "CAR") ? VehicleType::CAR : VehicleType::MOTORBIKE;
}

std::string VehicleRepository::statusToString(ParkingStatus status) {
    return (status == ParkingStatus::EXITED) ? "EXITED" : "IN_PARKING";
}

ParkingStatus VehicleRepository::stringToStatus(const std::string& str) {
    return (str == "EXITED") ? ParkingStatus::EXITED : ParkingStatus::IN_PARKING;
}
