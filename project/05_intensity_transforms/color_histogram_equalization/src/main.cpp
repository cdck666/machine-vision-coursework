#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include <opencv2/opencv.hpp>

cv::Mat loadColor(const char* path) {
    const auto image = cv::imread(path, cv::IMREAD_COLOR);
    if (image.empty()) throw std::runtime_error(std::string("Cannot read ") + path);
    return image;
}

void saveImage(const char* path, const cv::Mat& image) {
    std::filesystem::create_directories("results");
    if (!cv::imwrite(path, image)) {
        throw std::runtime_error(std::string("Cannot save ") + path);
    }
}

cv::Mat equalizeColor(const cv::Mat& input) {
    std::vector<cv::Mat> bgr;
    cv::split(input, bgr);
    for (auto& channel : bgr) cv::equalizeHist(channel, channel);
    cv::Mat output;
    cv::merge(bgr, output);
    return output;
}

int main(int argc, char* argv[]) {
    const bool noGui = argc == 2 && std::string(argv[1]) == "--no-gui";
    if (argc != 1 && !noGui) {
        std::cerr << "Usage: color_histogram_equalization [--no-gui]\n";
        return 2;
    }
    try {
        const auto input = loadColor("assets/input.png");
        const auto result = equalizeColor(input);
        saveImage("results/equalized_bgr.png", result);
        const auto before = cv::mean(input);
        const auto after = cv::mean(result);
        std::cout << "Mean BGR before: " << cv::Vec3d(before[0], before[1], before[2])
                  << "\nMean BGR after: " << cv::Vec3d(after[0], after[1], after[2]) << '\n';
        if (!noGui) {
            cv::imshow("Original", input);
            cv::imshow("Equalized BGR", result);
            cv::waitKey(0);
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
