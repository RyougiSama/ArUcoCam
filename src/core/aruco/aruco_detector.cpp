#include "aruco_detector.hpp"

#include <opencv2/aruco.hpp>
#include <opencv2/aruco/dictionary.hpp>
#include <opencv2/core/mat.hpp>
#include <tuple>

MyArucoDetector::MyArucoDetector(cv::aruco::PREDEFINED_DICTIONARY_NAME dict_name)
    : detect_dict_(cv::aruco::getPredefinedDictionary(dict_name)) {}

auto MyArucoDetector::detect(const cv::Mat& img) -> std::tuple<ArucoIds, ArucoCorners> {
    ArucoIds ids;
    ArucoCorners corners;
    cv::aruco::detectMarkers(img, detect_dict_, corners, ids);

    return std::make_tuple(ids, corners);
}
