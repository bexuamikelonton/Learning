#pragma once

#include <ctime>
#include <string>

// Loại phương tiện
enum class VehicleType {
    MOTORBIKE,
    CAR
};

// Trạng thái gửi xe
enum class ParkingStatus {
    IN_PARKING,
    EXITED
};

// Thông tin một lượt gửi xe
struct Vehicle {
    std::string licensePlate;                         // Biển số xe đã chuẩn hóa (VD: "29E1-45678")
    VehicleType type = VehicleType::MOTORBIKE;        // Loại xe
    std::time_t checkInTime = 0;                      // Thời điểm vào (timestamp)
    std::time_t checkOutTime = 0;                     // Thời điểm ra (0 nếu chưa ra)
    ParkingStatus status = ParkingStatus::IN_PARKING; // Trạng thái hiện tại
    double fee = 0.0;                                 // Phí gửi xe (mặc định 0.0)
};
