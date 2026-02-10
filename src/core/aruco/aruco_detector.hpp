#pragma once

#include <opencv2/aruco/dictionary.hpp>
#include <opencv2/core/cvstd_wrapper.hpp>
#include <opencv2/core/mat.hpp>
#include <tuple>
#include <vector>

// Type alias
using ArucoIds = std::vector<int>;
using ArucoCorners = std::vector<std::vector<cv::Point2f>>;

class MyArucoDetector {
public:
    MyArucoDetector(cv::aruco::PREDEFINED_DICTIONARY_NAME dict_name = cv::aruco::DICT_6X6_250);

    [[nodiscard]]
    auto detect(const cv::Mat& img) -> std::tuple<ArucoIds, ArucoCorners>;

    void set_detect_dict(cv::aruco::PREDEFINED_DICTIONARY_NAME dict_name) {
        detect_dict_ = cv::aruco::getPredefinedDictionary(dict_name);
    }

private:
    cv::Ptr<cv::aruco::Dictionary> detect_dict_;
};
