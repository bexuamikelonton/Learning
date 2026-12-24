#pragma once

#include <string>

namespace config {
    // Sức chứa tối đa của bãi gửi xe
    inline constexpr int MAX_CAPACITY = 200;

    // Đường dẫn file CSV lưu trữ dữ liệu xe
    inline const std::string DATA_FILE = "data/vehicles.csv";

    // Đơn giá gửi xe theo giờ (VNĐ)
    inline constexpr double MOTORBIKE_RATE_PER_HOUR = 5000.0;
    inline constexpr double CAR_RATE_PER_HOUR = 20000.0;
}
