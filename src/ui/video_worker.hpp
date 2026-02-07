#pragma once

#include <opencv2/core/mat.hpp>
#include <opencv2/videoio.hpp>
#include <optional>
#include <string>

class VideoWorker {
public:
    VideoWorker() = default;

    ~VideoWorker();

    [[nodiscard]]
    auto open_stream(const std::string& stream_url) -> bool;

    void close_stream();

    [[nodiscard]]
    auto get_raw_frame() -> std::optional<cv::Mat>;

private:
    cv::VideoCapture cap_;
};
