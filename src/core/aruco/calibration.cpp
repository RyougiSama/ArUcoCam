#include "calibration.hpp"

#include <opencv2/core/persistence.hpp>
#include <utility>

auto CameraCalibrator::load_calibration_params(const std::string& filename) -> bool {
    cv::FileStorage fs(filename, cv::FileStorage::READ);

    if (!fs.isOpened()) {
        return false;
    }
    const auto rms_node = fs["rms"];
    auto camera_matrix = fs["camera_matrix"].mat();
    auto dist_coeffs = fs["dist_coeffs"].mat();
    const auto rvecs = fs["rotation_vectors"].mat();
    const auto tvecs = fs["translation_vectors"].mat();

    if (rms_node.empty() || camera_matrix.empty() || dist_coeffs.empty()) {
        return false;
    }
    const auto rms = rms_node.real();

    std::vector<cv::Mat> rvecs_list;
    rvecs_list.reserve(rvecs.rows);
    if (!rvecs.empty()) {
        for (int i{}; i < rvecs.rows; ++i) {
            rvecs_list.emplace_back(rvecs.row(i).clone());
        }
    }

    std::vector<cv::Mat> tvecs_list;
    tvecs_list.reserve(tvecs.rows);
    if (!tvecs.empty()) {
        for (int i{}; i < tvecs.rows; ++i) {
            tvecs_list.emplace_back(tvecs.row(i).clone());
        }
    }

    fs.release();
    calib_params_.set_params(rms, std::move(camera_matrix), std::move(dist_coeffs),
                             std::move(rvecs_list), std::move(tvecs_list));
    return true;
}
