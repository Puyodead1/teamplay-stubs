// SPDX-License-Identifier: GPL-3.0-only
// Copyright (c) 2026 Puyodead1

#include <iostream>
#include <opencv2/opencv.hpp>

int main() {
  cv::VideoCapture cap(0);
  if (!cap.isOpened()) {
    std::cout << "Failed to open camera" << std::endl;
    return -1;
  }

  std::cout << "Camera opened successfully" << std::endl;
  std::cout << "Width: " << cap.get(cv::CAP_PROP_FRAME_WIDTH) << std::endl;
  std::cout << "Height: " << cap.get(cv::CAP_PROP_FRAME_HEIGHT) << std::endl;

  cv::Mat frame;
  cap.read(frame);
  if (frame.empty()) {
    std::cout << "Failed to capture frame" << std::endl;
    return -1;
  }

  std::cout << "Frame captured: " << frame.cols << "x" << frame.rows
            << std::endl;
  cv::imwrite("test_frame.png", frame);
  std::cout << "Saved test_frame.png" << std::endl;

  cap.release();
  return 0;
}