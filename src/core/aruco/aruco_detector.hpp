#pragma once

#include "aruco/calibration.hpp"

#include <opencv2/core/mat.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/objdetect/aruco_detector.hpp>
#include <opencv2/objdetect/aruco_dictionary.hpp>
#include <optional>
#include <print>
#include <tuple>
#include <vector>

// Type alias
using ArucoIds = std::vector<int>;
using ArucoCorners = std::vector<cv::Point2f>;
using ArucoCornersVec = std::vector<ArucoCorners>;

struct ArucoData {
    void print_data() const {
        std::println("ArucoData: dist={} mm, roll={}, pitch={}, yaw={}", distance, roll, pitch,
                     yaw);
    }

    double distance;
    double roll;
    double pitch;
    double yaw;
    cv::Mat rvec;
    cv::Mat tvec;
};

class MyArucoDetector {
public:
    MyArucoDetector(CalibrationParams calib_params, double marker_length,
                    cv::aruco::PredefinedDictionaryType dict_name = cv::aruco::DICT_6X6_250);

    [[nodiscard]]
    static auto create_default_detector() -> MyArucoDetector;

    [[nodiscard]]
    auto detect(const cv::Mat& img) -> std::tuple<ArucoIds, ArucoCornersVec>;

    [[nodiscard]]
    auto calc_aruco_pose(const ArucoCorners& corners) -> std::optional<ArucoData>;

    void set_detect_dict(cv::aruco::PredefinedDictionaryType dict_name) {
        detect_dict_ = cv::aruco::getPredefinedDictionary(dict_name);
    }

    void draw_frame_axes(cv::Mat& image, const cv::Mat& rvec, const cv::Mat& tvec,
                         double length = 1.0);

private:
    static auto make_obj_points(double marker_length) -> cv::Mat;

    cv::aruco::Dictionary detect_dict_;
    // cv::aruco::DetectorParameters detect_params_;
    cv::aruco::ArucoDetector detector_;
    CalibrationParams calib_params_;
    double marker_length_{};
    cv::Mat obj_points_;
};
