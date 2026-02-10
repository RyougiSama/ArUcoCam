#pragma once

#include <opencv2/core/hal/interface.h>
#include <opencv2/core/mat.hpp>
#include <print>

#ifdef DEBUG_MODE
#    define LOG_DEBUG(msg, ...) std::println("[DEBUG] " msg, ##__VA_ARGS__)
#    define LOG_INFO(msg, ...) std::println("[INFO] " msg, ##__VA_ARGS__)
#    define LOG_ERROR(msg, ...) std::println(stderr, "[ERROR] " msg, ##__VA_ARGS__)
#    define LOG_MAT_TYPE(mat) impl_print_mat_type(mat)
#else
#    define LOG_DEBUG(msg, ...)
#    define LOG_INFO(msg, ...)
#    define LOG_ERROR(msg, ...)
#    define LOG_MAT_TYPE(mat)
#endif

#ifdef DEBUG_MODE

inline void impl_print_mat_type(const cv::Mat& mat) {
    switch (mat.type()) {
        case CV_8UC1:
            std::println("CV_8UC1");
            break;
        case CV_8UC3:
            std::println("CV_8UC3");
            break;
        case CV_32FC1:
            std::println("CV_32FC1");
            break;
        case CV_32FC3:
            std::println("CV_32FC3");
            break;
        default:
            std::println("Not record matrix type");
            break;
    }
}

#endif
