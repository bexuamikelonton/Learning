#pragma once

#include <string>
#include <vector>

#include "config.h"
#include "database/Vehicle.h"

class VehicleRepository {
public:
    // Constructor: tự động nạp dữ liệu từ file CSV
    explicit VehicleRepository(const std::string& filePath = config::DATA_FILE);

    // Thêm xe mới vào bãi (kiểm tra bãi đầy và trùng biển số đang gửi)
    bool addVehicle(const std::string& plate, VehicleType type);

    // Cho xe ra khỏi bãi, tính phí gửi xe và trả về qua biến outFee
    bool checkoutVehicle(const std::string& plate, double& outFee);

    // Xóa bản ghi xe theo biển số khỏi danh sách
    bool removeVehicle(const std::string& plate);

    // Lấy toàn bộ danh sách xe (phục vụ tìm kiếm và thống kê ở Phần 2B)
    const std::vector<Vehicle>& getAllVehicles() const;

    // Đếm số lượng xe hiện đang ở trạng thái IN_PARKING
    int getCurrentCount() const;

    // Đọc và ghi dữ liệu ra file CSV
    void loadFromFile();
    void saveToFile() const;

private:
    std::string dataFile_;
    std::vector<Vehicle> vehicles_;

    // Hàm phụ trợ tính phí theo thời gian gửi (làm tròn lên theo giờ, tối thiểu 1 giờ)
    static double calculateFee(VehicleType type, std::time_t checkIn, std::time_t checkOut);

    // Hàm phụ trợ chuyển đổi enum <-> chuỗi khi đọc/ghi CSV
    static std::string typeToString(VehicleType type);
    static VehicleType stringToType(const std::string& str);
    static std::string statusToString(ParkingStatus status);
    static ParkingStatus stringToStatus(const std::string& str);
};
