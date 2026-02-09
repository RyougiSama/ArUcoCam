#include "prep_methods/my_prep_way.hpp"

#include <gtest/gtest.h>
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/core/mat.hpp>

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
