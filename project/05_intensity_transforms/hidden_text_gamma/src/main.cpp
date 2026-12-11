#include <cmath>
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

struct Options {
    double gamma;
    bool showWindow = true;
};

Options parseOptions(int argc, char* argv[], double defaultGamma) {
    Options options{defaultGamma};
    for (int i = 1; i < argc; ++i) {
        const std::string flag = argv[i];
        if (flag == "--no-gui") {
            options.showWindow = false;
        } else if (flag == "--gamma" && i + 1 < argc) {
            const std::string value = argv[++i];
            size_t consumed = 0;
            options.gamma = std::stod(value, &consumed);
            if (consumed != value.size() || !std::isfinite(options.gamma) || options.gamma <= 0) {
                throw std::invalid_argument("Gamma must be a finite positive number.");
            }
        } else {
            throw std::invalid_argument("Usage: [--gamma value] [--no-gui]");
        }
    }
    return options;
}

unsigned char gammaValue(unsigned char value, double gamma) {
    const double normalized = value / 255.0;
    return cv::saturate_cast<unsigned char>(255.0 * std::pow(normalized, gamma));
}

cv::Mat gammaLut(const cv::Mat& input, double gamma) {
    cv::Mat table(1, 256, CV_8U);
    for (int i = 0; i < table.cols; ++i) {
        table.at<unsigned char>(0, i) = gammaValue(static_cast<unsigned char>(i), gamma);
    }
    cv::Mat output;
    cv::LUT(input, table, output);
    return output;
}

int main(int argc, char* argv[]) {
    try {
        const auto options = parseOptions(argc, argv, 0.22);
        const auto input = loadColor("assets/hidden_text.jpg");
        const auto result = gammaLut(input, options.gamma);
        saveImage("results/enhanced_text.png", result);
        // Magnify the text area in the supplied 1281 x 720 classroom image.
        const cv::Rect textRegion(865, 258, 335, 90);
        cv::Mat detail;
        cv::resize(result(textRegion), detail, {}, 3, 3, cv::INTER_LINEAR);
        saveImage("results/text_detail.png", detail);
        std::cout << "Gamma: " << options.gamma << "\nSaved: results/enhanced_text.png"
                  << " and results/text_detail.png\n";
        if (options.showWindow) {
            cv::namedWindow("Original", cv::WINDOW_NORMAL);
            cv::namedWindow("Gamma - Revealed Text", cv::WINDOW_NORMAL);
            cv::imshow("Original", input);
            cv::imshow("Gamma - Revealed Text", result);
            cv::imshow("Text Detail", detail);
            cv::resizeWindow("Original", 900, 506);
            cv::resizeWindow("Gamma - Revealed Text", 900, 506);
            cv::waitKey(0);
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
