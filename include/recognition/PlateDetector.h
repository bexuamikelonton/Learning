#pragma once
#include<opencv2/opencv.hpp>
#include<opencv2/dnn.hpp> 
#include<string>
#include<vector>
#include "config.h"
struct Detection{
    cv::Rect box;
    float confidence;
};

class PlateDetector {
private:
    cv::dnn::Net net;
    int input_size;
    float conf_thres;
    float nms_thres;
public:
    PlateDetector(const std::string& modelPath, int inputSize = config::PLATE_INPUT_SIZE, float confThres = config::PLATE_CONF_THRES, float nmsThres = config::PLATE_NMS_THRES);
    std::vector<Detection> detect(const cv::Mat& img);
    bool cropBest(const cv::Mat& img, cv::Mat& plate);
};


