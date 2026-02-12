#include "aruco/aruco_detector.hpp"
#include "aruco/calibration.hpp"
#include "prep_methods/my_prep_way.hpp"

#include <chrono>
#include <gtest/gtest.h>
#include <iostream>
#include <opencv2/calib3d.hpp>
#include <opencv2/core.hpp>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/operations.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/videoio.hpp>
#include <print>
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

TEST(MyPreprocessAlgorithm, preprocess) {
    constexpr int TEST_TIME{10};

    const std::string img_path = "/home/shiki/CodeSpaces/CppProjects/ArUcoCam/images/img_0.png";
    auto img = cv::imread(img_path);

    MyPreprocessAlgorithm algorithm;
    const auto start = std::chrono::steady_clock::now();
    for (int i{}; i < TEST_TIME; ++i) {
        const auto processed_img = algorithm.process(img);
    }
    const auto end = std::chrono::steady_clock::now();
    const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::println("Time elapse: {:.2f} ms", static_cast<double>(duration.count()) / TEST_TIME);
}

TEST(MyArucoDetector, detect) {
    CameraCalibrator calibrator;
    ASSERT_TRUE(calibrator.load_calibration_params(
        "/home/shiki/CodeSpaces/CppProjects/ArUcoCam/data/calibration_params.yaml"));
    MyArucoDetector aruco_detector(calibrator.take_calibration_params(), 40);

    const std::string img_path = "/home/shiki/CodeSpaces/CppProjects/ArUcoCam/images/img_0.png";
    auto img = cv::imread(img_path);

    auto [ids, corners_vec] = aruco_detector.detect(img);
    EXPECT_EQ(corners_vec.size(), 1);
    EXPECT_EQ(ids.size(), 1);
    EXPECT_EQ(ids[0], 0);

    const auto pose_opt = aruco_detector.calc_aruco_pose(corners_vec[0]);
    ASSERT_TRUE(pose_opt);
    pose_opt->print_data();

    // aruco_detector.draw_frame_axes(mat, pose_opt->rvec, pose_opt->tvec);
    // cv::imshow("Draw", mat);
    // cv::waitKey();
    // cv::destroyAllWindows();
}

// TEST(Calibration, load_calibratoin_params) {}

#if 0
TEST(MyArucoDetector, DISABLED_real_time_stream) {
    const std::string url = "http://10.136.175.147:8080/video";
    cv::VideoCapture cap(url);

    ASSERT_TRUE(cap.isOpened()) << "无法打开流\n";

    MyArucoDetector detector(40.0);

    cv::Mat frame;
    while (true) {
        cap >> frame;
        ASSERT_FALSE(frame.empty());

        auto [ids, corners] = detector.detect(frame);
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
#endif
