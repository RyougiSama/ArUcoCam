#pragma once

#include "prep_methods/my_prep_way.hpp"

#include <cstdint>
#include <opencv2/core/mat.hpp>

enum class PreprocessMethod : uint8_t {
    None,
    My_Way,
    CLAHE,
};

class ImagePreprocess {
    friend class VideoWorker;

public:
    explicit ImagePreprocess(PreprocessMethod prep_method = PreprocessMethod::None)
        : curr_prep_method_(prep_method) {}

    auto operator()(const cv::Mat& raw_img) const -> cv::Mat;

private:
    PreprocessMethod curr_prep_method_;
    MyPreprocessAlgorithm my_prep_way_;
};
