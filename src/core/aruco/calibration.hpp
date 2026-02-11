#pragma once

#include <opencv2/core/mat.hpp>
#include <opencv2/core/types.hpp>
#include <string>
#include <utility>
#include <vector>

class CalibrationParams {
public:
    CalibrationParams() = default;

    CalibrationParams(double rms, cv::Mat camera_matrix, cv::Mat dist_coeffs,
                      std::vector<cv::Mat> rvecs, std::vector<cv::Mat> tvecs)
        : rms_(rms), camera_matrix_(std::move(camera_matrix)), dist_coeffs_(std::move(dist_coeffs)),
          rvecs_(std::move(rvecs)), tvecs_(std::move(tvecs)) {}

    void set_params(double rms, cv::Mat camera_matrix, cv::Mat dist_coeffs,
                    std::vector<cv::Mat> rvecs, std::vector<cv::Mat> tvecs) {
        rms_ = rms;
        camera_matrix_ = std::move(camera_matrix);
        dist_coeffs_ = std::move(dist_coeffs);
        rvecs_ = std::move(rvecs);
        tvecs_ = std::move(tvecs);
    }

private:
    double rms_{};
    cv::Mat camera_matrix_;
    cv::Mat dist_coeffs_;
    std::vector<cv::Mat> rvecs_;
    std::vector<cv::Mat> tvecs_;
};

class CameraCalibrator {
public:
    auto load_calibration_params(const std::string& filename) -> bool;

private:
    // cv::Size board_size_{9, 6};
    CalibrationParams calib_params_;
};
