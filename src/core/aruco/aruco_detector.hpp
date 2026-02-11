#pragma once

#include <opencv2/core/mat.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/objdetect/aruco_detector.hpp>
#include <opencv2/objdetect/aruco_dictionary.hpp>
#include <tuple>
#include <vector>

// Type alias
using ArucoIds = std::vector<int>;
using ArucoCorners = std::vector<std::vector<cv::Point2f>>;

class MyArucoDetector {
public:
    MyArucoDetector(cv::aruco::PredefinedDictionaryType dict_name = cv::aruco::DICT_6X6_250);

    [[nodiscard]]
    auto detect(const cv::Mat& img) -> std::tuple<ArucoIds, ArucoCorners>;

    void set_detect_dict(cv::aruco::PredefinedDictionaryType dict_name) {
        detect_dict_ = cv::aruco::getPredefinedDictionary(dict_name);
    }

private:
    cv::aruco::Dictionary detect_dict_;
    cv::aruco::DetectorParameters detect_params_;
    cv::aruco::ArucoDetector detector_;
};
