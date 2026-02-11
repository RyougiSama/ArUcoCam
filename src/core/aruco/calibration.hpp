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
          rvecs_(std::move(rvecs)), tvecs_(std::move(tvecs)), valid_(true) {}

    void set_params(double rms, cv::Mat camera_matrix, cv::Mat dist_coeffs,
                    std::vector<cv::Mat> rvecs, std::vector<cv::Mat> tvecs) {
        rms_ = rms;
        camera_matrix_ = std::move(camera_matrix);
        dist_coeffs_ = std::move(dist_coeffs);
        rvecs_ = std::move(rvecs);
        tvecs_ = std::move(tvecs);
        valid_ = true;
    }

    [[nodiscard]]
    auto is_valid() const -> bool {
        return valid_;
    }

    [[nodiscard]]
    auto camera_matrix() const -> cv::Mat {
        return camera_matrix_;
    }

    [[nodiscard]]
    auto dist_coeffs() const -> cv::Mat {
        return dist_coeffs_;
    }

private:
    double rms_{};
    cv::Mat camera_matrix_;
    cv::Mat dist_coeffs_;
    std::vector<cv::Mat> rvecs_;
    std::vector<cv::Mat> tvecs_;
    bool valid_{false};
};

class CameraCalibrator {
public:
    [[nodiscard]]
    auto load_calibration_params(const std::string& filename) -> bool;

    [[nodiscard]]
    auto take_calibration_params() -> CalibrationParams {
        return std::move(calib_params_);
    }

private:
    // cv::Size board_size_{9, 6};
    CalibrationParams calib_params_;
};
