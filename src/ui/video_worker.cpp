#include "video_worker.hpp"

#include <opencv2/core/mat.hpp>
#include <opencv2/videoio.hpp>
#include <optional>
#include <string>

auto VideoWorker::open_stream(const std::string& stream_url) -> bool {
    close_stream();

    return cap_.open(stream_url);
}

VideoWorker::~VideoWorker() {
    close_stream();
}

void VideoWorker::close_stream() {
    if (cap_.isOpened()) {
        cap_.release();
    }
}

auto VideoWorker::get_raw_frame() -> std::optional<cv::Mat> {
    if (!cap_.isOpened()) {
        return std::nullopt;
    }
    cv::Mat frame;
    cap_ >> frame;
    if (frame.empty()) {
        return std::nullopt;
    }
    return frame;
}
