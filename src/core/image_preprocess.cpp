#include "image_preprocess.hpp"

#include <opencv2/core/mat.hpp>
#include <opencv2/imgproc.hpp>

auto ImagePreprocess::operator()(const cv::Mat& raw_img) const -> cv::Mat {
    switch (curr_prep_method_) {
        case PreprocessMethod::None:
            return raw_img;
        case PreprocessMethod::My_Way: {
            return my_prep_way_.process(raw_img);
        }
        case PreprocessMethod::CLAHE: {
            cv::Mat processed_img;
            auto clahe = cv::createCLAHE();
            clahe->setClipLimit(2.0);
            clahe->apply(raw_img, processed_img);
            return processed_img;
        }
    }
    return raw_img;
}
