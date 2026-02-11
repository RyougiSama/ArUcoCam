#include "aruco_detector.hpp"

#include <opencv2/core/mat.hpp>
#include <opencv2/objdetect/aruco_detector.hpp>
#include <opencv2/objdetect/aruco_dictionary.hpp>
#include <tuple>

MyArucoDetector::MyArucoDetector(cv::aruco::PredefinedDictionaryType dict_name)
    : detect_dict_(cv::aruco::getPredefinedDictionary(dict_name)),
      detector_(detect_dict_, detect_params_) {}

auto MyArucoDetector::detect(const cv::Mat& img) -> std::tuple<ArucoIds, ArucoCorners> {
    ArucoIds ids;
    ArucoCorners corners;
    detector_.detectMarkers(img, corners, ids);

    return std::make_tuple(ids, corners);
}
