#include "aruco/aruco_detector.hpp"
#include "prep_methods/my_prep_way.hpp"

#include <gtest/gtest.h>
#include <iostream>
#include <opencv2/aruco.hpp>
#include <opencv2/core.hpp>
#include <opencv2/core/mat.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/videoio.hpp>
#include <string>

TEST(MyPreprocessAlgorithm, clip_test) {
    cv::Mat src = (cv::Mat_<int>(1, 6) << 12, 9, 8, 1, 2, -1);
    std::cout << src << '\n';
    MyPreprocessAlgorithm::clip(src, 2, 8);

    cv::min(src, 8, src);
    cv::max(src, 2, src);
    std::cout << src << '\n';

    double min_val{};
    double max_val{};
    cv::minMaxLoc(src, &min_val, &max_val);

    EXPECT_EQ(min_val, 2);
    EXPECT_EQ(max_val, 8);
}

TEST(MyArucoDetector, DISABLED_detect) {
    MyArucoDetector aruco_detector;
    const std::string img_path = "/home/shiki/CodeSpaces/CppProjects/ArUcoCam/images/img_0.png";
    auto mat = cv::imread(img_path);

    cv::Ptr<cv::aruco::Dictionary> dictionary =
        cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);

    cv::Mat marker;
    cv::aruco::drawMarker(dictionary, 0, 200, marker);
    cv::imwrite("marker0.png", marker);

    std::vector<int> ids;
    std::vector<std::vector<cv::Point2f>> corners;
    cv::aruco::detectMarkers(mat, dictionary, corners, ids);
    if (ids.size() > 0) {
        cv::aruco::drawDetectedMarkers(mat, corners, ids);
    }
    cv::imshow("out", mat);
    cv::waitKey(0);
    cv::destroyAllWindows();

    // auto [ids, corners] = aruco_detector.detect(mat);
    // EXPECT_EQ(corners.size(), 1);
    // EXPECT_EQ(ids.size(), 1);
    // EXPECT_EQ(ids[0], 0);
}

TEST(MyArucoDetector, real_time_stream) {
    const std::string url = "http://10.136.175.147:8080/video";
    cv::VideoCapture cap(url);

    ASSERT_TRUE(cap.isOpened()) << "无法打开流\n";

    cv::Ptr<cv::aruco::Dictionary> dictionary =
        cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);

    cv::Mat frame;
    while (true) {
        cap >> frame;
        ASSERT_FALSE(frame.empty());

        std::vector<int> ids;
        std::vector<std::vector<cv::Point2f>> corners;
        cv::aruco::detectMarkers(frame, dictionary, corners, ids);
        if (ids.size() > 0) {
            cv::aruco::drawDetectedMarkers(frame, corners, ids);
        }

        cv::imshow("stream", frame);

        if (cv::waitKey(1) == 'q') {
            std::cout << "用户按下 q 键，退出程序！\n";
            break;
        }
    }

    cap.release();
    cv::destroyAllWindows();
}
