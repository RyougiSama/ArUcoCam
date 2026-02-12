#include "aruco_detector.hpp"

#include "aruco/calibration.hpp"

#include <cmath>
#include <exception>
#include <opencv2/calib3d.hpp>
#include <opencv2/core.hpp>
#include <opencv2/core/cvdef.h>
#include <opencv2/core/hal/interface.h>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/operations.hpp>
#include <opencv2/objdetect/aruco_detector.hpp>
#include <opencv2/objdetect/aruco_dictionary.hpp>
#include <optional>
#include <print>
#include <tuple>
#include <utility>

namespace {

auto is_rotation_matrix(const cv::Mat& mat) -> bool {
    if (mat.rows != 3 || mat.cols != 3 || (mat.type() != CV_32F && mat.type() != CV_64F)) {
        return false;
    }

    cv::Mat mat_t;
    cv::transpose(mat, mat_t);

    cv::Mat should_be_identity = mat * mat_t;
    cv::Mat identity = cv::Mat::eye(3, 3, mat.type());
    cv::Mat diff = identity - should_be_identity;
    const auto n = cv::norm(diff);

    return n < 1e-6;
}

auto rotation_matrix_to_euler_angles(const cv::Mat& mat) -> cv::Mat {
    cv::Mat mat_double;
    mat.convertTo(mat_double, CV_64F);

    const auto sy = sqrt(pow(mat_double.at<double>(0, 0), 2) + pow(mat_double.at<double>(1, 0), 2));
    const auto singular = sy < 1e-6;

    double x{};
    double y{};
    double z{};

    if (!singular) {
        x = atan2(mat_double.at<double>(2, 1), mat_double.at<double>(2, 2));
        y = atan2(-mat_double.at<double>(2, 0), sy);
        z = atan2(mat_double.at<double>(1, 0), mat_double.at<double>(0, 0));
    } else {
        x = atan2(-mat_double.at<double>(1, 2), mat_double.at<double>(1, 1));
        y = atan2(-mat_double.at<double>(2, 0), sy);
        z = 0.0;
    }

    cv::Mat euler_angles = (cv::Mat_<double>(1, 3) << x, y, z);
    return euler_angles;
}

} // namespace

auto MyArucoDetector::make_obj_points(double marker_length) -> cv::Mat {
    const auto half_len = static_cast<float>(marker_length * 0.5);
    const cv::Mat obj_points =
        (cv::Mat_<float>(4, 3) << -half_len, half_len, 0.0F, half_len, half_len, 0.0F, half_len,
         -half_len, 0.0F, -half_len, -half_len, 0.0F);
    return obj_points;
}

MyArucoDetector::MyArucoDetector(CalibrationParams calib_params, double marker_length,
                                 cv::aruco::PredefinedDictionaryType dict_name)
    : detect_dict_(cv::aruco::getPredefinedDictionary(dict_name)), detector_(detect_dict_),
      calib_params_(std::move(calib_params)), marker_length_(marker_length),
      obj_points_(make_obj_points(marker_length_)) {}

auto MyArucoDetector::create_default_detector() -> MyArucoDetector {
    CameraCalibrator calibrator;
    constexpr auto CALIBRATION_FILE =
        "/home/shiki/CodeSpaces/CppProjects/ArUcoCam/data/calibration_params.yaml";

    if (!calibrator.load_calibration_params(CALIBRATION_FILE)) {
        std::println(stderr, "Fatal: failed to load calibration file: {}", CALIBRATION_FILE);
        std::terminate();
    }

    return {calibrator.take_calibration_params(), 40};
}

auto MyArucoDetector::detect(const cv::Mat& img) -> std::tuple<ArucoIds, ArucoCornersVec> {
    ArucoIds ids;
    ArucoCornersVec corners;
    detector_.detectMarkers(img, corners, ids);

    return std::make_tuple(ids, corners);
}

auto MyArucoDetector::calc_aruco_pose(const ArucoCorners& corners) -> std::optional<ArucoData> {
    if (!calib_params_.is_valid()) {
        return std::nullopt;
    }
    cv::Mat rvec;
    cv::Mat tvec;
    cv::solvePnP(obj_points_, corners, calib_params_.camera_matrix(), calib_params_.dist_coeffs(),
                 rvec, tvec);

    cv::Mat rotation_matrix;
    cv::Rodrigues(rvec, rotation_matrix);
    if (!is_rotation_matrix(rotation_matrix)) {
        return std::nullopt;
    }

    const auto dist = cv::norm(tvec);

    const auto euler_angles = rotation_matrix_to_euler_angles(rotation_matrix);
    const auto roll = euler_angles.at<double>(0) * 180.0 / CV_PI;
    const auto pitch = euler_angles.at<double>(1) * 180.0 / CV_PI;
    const auto yaw = euler_angles.at<double>(2) * 180.0 / CV_PI;

    return ArucoData{
        .distance = dist, .roll = roll, .pitch = pitch, .yaw = yaw, .rvec = rvec, .tvec = tvec};
}

void MyArucoDetector::draw_frame_axes(cv::Mat& image, const cv::Mat& rvec, const cv::Mat& tvec,
                                      double length) {
    cv::drawFrameAxes(image, calib_params_.camera_matrix(), calib_params_.dist_coeffs(), rvec, tvec,
                      static_cast<float>(marker_length_ * length));
}
