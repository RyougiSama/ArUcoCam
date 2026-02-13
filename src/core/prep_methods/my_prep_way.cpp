#include "my_prep_way.hpp"

#include <opencv2/core.hpp>
#include <opencv2/core/hal/interface.h>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/imgproc.hpp>

MyPreprocessAlgorithm::MyPreprocessAlgorithm()
    : prefilter_ksize_(cv::Size(5, 5)), ssr_sigma_(80), downsample_scale_factor_(0.1),
      truncated_factor_(2.5) {}

auto MyPreprocessAlgorithm::process(const cv::Mat& raw_img) const -> cv::Mat {
    cv::Mat output_img;
    raw_img.convertTo(output_img, CV_32F);

    cv::GaussianBlur(raw_img, output_img, prefilter_ksize_, 0);
    output_img = ssr_with_downsample(output_img, ssr_sigma_, downsample_scale_factor_);
    truncated_linear_stretch(output_img, truncated_factor_);

    output_img.convertTo(output_img, CV_8U);
    return output_img;
}

auto MyPreprocessAlgorithm::ssr_with_downsample(const cv::Mat& raw_img, double sigma,
                                                double scale_factor) -> cv::Mat {
    cv::Mat raw_img_float;

    if (raw_img.type() != CV_32F) {
        raw_img.convertTo(raw_img_float, CV_32F);
    } else {
        raw_img_float = raw_img;
    }

    // Downsample raw image
    cv::Mat illuminance_img;
    cv::resize(raw_img, illuminance_img, cv::Size(), scale_factor, scale_factor, cv::INTER_LINEAR);

    // Convert to CV_32F if necessary
    if (illuminance_img.type() != CV_32F) {
        illuminance_img.convertTo(illuminance_img, CV_32F);
    }

    // Extract illuminance component
    cv::GaussianBlur(illuminance_img, illuminance_img, cv::Size(0, 0), sigma * scale_factor);
    cv::log(illuminance_img + 1.0, illuminance_img);

    // Upsample to raw size
    cv::resize(illuminance_img, illuminance_img, raw_img.size());

    // Calculate reflection component (Retinex output)
    cv::Mat retinex_img;
    cv::log(raw_img_float + 1.0, retinex_img);
    retinex_img -= illuminance_img;

    return retinex_img;
}

void MyPreprocessAlgorithm::clip(cv::Mat& mat, double min_val, double max_val) {
    cv::min(mat, max_val, mat);
    cv::max(mat, min_val, mat);
}

void MyPreprocessAlgorithm::truncated_linear_stretch(cv::Mat& mat, double k) {
    // Calculate mean and standard deviation
    cv::Scalar mean;
    cv::Scalar stddev;
    cv::meanStdDev(mat, mean, stddev);
    const auto mean_val = mean[0];
    const auto stddev_val = stddev[0];

    const auto min_val = mean_val - (k * stddev_val);
    const auto max_val = mean_val + (k * stddev_val);

    // Limit the range of pixels
    clip(mat, min_val, max_val);

    // Normalize clipped image to [0, 255]
    cv::normalize(mat, mat, 0, 255, cv::NORM_MINMAX);
}
