#pragma once

#include <string>

namespace config {
    // Sức chứa tối đa của bãi gửi xe
    inline constexpr int MAX_CAPACITY = 200;

    // Đường dẫn file CSV lưu trữ dữ liệu xe
    inline const std::string DATA_FILE = "data/vehicles.csv";
    inline const std::string DATA_MODEL ="model/plate_detector.onnx";

    // Đơn giá gửi xe theo giờ (VNĐ)
    constexpr double MOTORBIKE_RATE_PER_HOUR = 5000.0;
    constexpr double CAR_RATE_PER_HOUR = 20000.0;

    constexpr int PLATE_INPUT_SIZE = 640;
    constexpr float PLATE_CONF_THRES = 0.4f;
    constexpr float PLATE_NMS_THRES = 0.45f;

}

