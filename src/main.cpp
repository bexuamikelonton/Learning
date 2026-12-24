#include <opencv2/opencv.hpp>
#include <iostream>

int main() {
    // In ra phiên bản OpenCV đang sử dụng
    std::cout << "OpenCV version: " << CV_VERSION << std::endl;

    // Tạo một ảnh đen kích thước 400x400 và vẽ một hình tròn màu xanh lá
    cv::Mat image = cv::Mat::zeros(400, 400, CV_8UC3);
    cv::circle(image, cv::Point(200, 200), 100, cv::Scalar(0, 255, 0), -1);

    cv::imshow("Test OpenCV", image);
    cv::waitKey(0);
    return 0;
}
