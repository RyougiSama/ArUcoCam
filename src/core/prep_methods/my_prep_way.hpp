#pragma once

#include <opencv2/core/mat.hpp>
#include <opencv2/core/types.hpp>

class MyPreprocessAlgorithm {
public:
    MyPreprocessAlgorithm();

    [[nodiscard]]
    auto process(const cv::Mat& raw_img) const -> cv::Mat;

    [[nodiscard]]
    static auto ssr_with_downsample(const cv::Mat& raw_img, double sigma = 80,
                                    double scale_factor = 0.5) -> cv::Mat;

    static void clip(cv::Mat& mat, double min_val, double max_val);

    static void truncated_linear_stretch(cv::Mat& mat, double k = 2.5);

    void set_params(double ssr_sigma, double downsample_scale_factor, double truncated_factor) {
        ssr_sigma_ = ssr_sigma;
        downsample_scale_factor_ = downsample_scale_factor;
        truncated_factor_ = truncated_factor;
    }

private:
    cv::Size prefilter_ksize_;
    double ssr_sigma_;
    double downsample_scale_factor_;
    double truncated_factor_;
};
