#pragma once

#include <cstdint>
#include <opencv2/core/mat.hpp>

enum class PreprocessMethod : uint8_t {
    None,
    My_Way,
    CLAHE,
};

class ImagePreprocess {
public:
    explicit ImagePreprocess(PreprocessMethod prep_method = PreprocessMethod::None)
        : curr_prep_method(prep_method) {}

    auto operator()(const cv::Mat& raw_img) const -> cv::Mat;

    PreprocessMethod curr_prep_method;
};
