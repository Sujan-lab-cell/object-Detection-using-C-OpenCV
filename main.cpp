#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include <fstream>
#include <iostream>
#include <vector>

int main(int argc, char** argv) {
    const std::string modelTxt = "MobileNetSSD_deploy.prototxt";
    const std::string modelBin = "MobileNetSSD_deploy.caffemodel";
    const std::string faceCascadeFile = "haarcascade_frontalface_default.xml";
    const std::string eyeCascadeFile = "haarcascade_eye.xml";
    const std::string labelsFile = "object_labels.txt";

    // Load labels
    std::vector<std::string> labels;
    std::ifstream ifs(labelsFile);
    if (!ifs.is_open()) {
        std::cerr << "Failed to open labels file: " << labelsFile << '\n';
    } else {
        std::string line;
        while (std::getline(ifs, line)) if (!line.empty()) labels.push_back(line);
    }

    // Load DNN model
    cv::dnn::Net net;
    try {
        net = cv::dnn::readNetFromCaffe(modelTxt, modelBin);
    } catch (const cv::Exception& e) {
        std::cerr << "Error loading DNN model: " << e.what() << '\n';
        return 1;
    }

    // Load Haar cascades
    cv::CascadeClassifier faceCascade, eyeCascade;
    if (!faceCascade.load(faceCascadeFile))
        std::cerr << "Warning: could not load " << faceCascadeFile << '\n';
    if (!eyeCascade.load(eyeCascadeFile))
        std::cerr << "Warning: could not load " << eyeCascadeFile << '\n';

    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Failed to open camera\n";
        return 1;
    }

    cv::Mat frame;
    const float inScaleFactor = 0.007843f;
    const cv::Scalar meanVal(127.5, 127.5, 127.5);
    const float confidenceThreshold = 0.5f;

    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        // DNN detection
        cv::Mat inputBlob = cv::dnn::blobFromImage(frame, inScaleFactor, cv::Size(300,300), meanVal, false);
        net.setInput(inputBlob);
        cv::Mat detection = net.forward();

        cv::Mat detectionMat(detection.size[2], detection.size[3], CV_32F, detection.ptr<float>());
        for (int i = 0; i < detectionMat.rows; i++) {
            float conf = detectionMat.at<float>(i, 2);
            if (conf > confidenceThreshold) {
                int idx = static_cast<int>(detectionMat.at<float>(i, 1));
                int xLeftBottom = static_cast<int>(detectionMat.at<float>(i, 3) * frame.cols);
                int yLeftBottom = static_cast<int>(detectionMat.at<float>(i, 4) * frame.rows);
                int xRightTop = static_cast<int>(detectionMat.at<float>(i, 5) * frame.cols);
                int yRightTop = static_cast<int>(detectionMat.at<float>(i, 6) * frame.rows);

                cv::rectangle(frame, cv::Point(xLeftBottom, yLeftBottom), cv::Point(xRightTop, yRightTop), cv::Scalar(0, 255, 0), 2);
                std::string label = (idx >= 0 && idx < (int)labels.size()) ? labels[idx] : std::to_string(idx);
                char buf[100];
                std::snprintf(buf, sizeof(buf), "%s: %.2f", label.c_str(), conf);
                int baseLine = 0;
                cv::Size labelSize = cv::getTextSize(buf, cv::FONT_HERSHEY_SIMPLEX, 0.5, 1, &baseLine);
                int top = std::max(yLeftBottom, labelSize.height);
                cv::rectangle(frame, cv::Point(xLeftBottom, top - labelSize.height), cv::Point(xLeftBottom + labelSize.width, top + baseLine), cv::Scalar(255, 255, 255), cv::FILLED);
                cv::putText(frame, buf, cv::Point(xLeftBottom, top), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0,0,0),1);
            }
        }

        // Haar face + eyes detection (optional)
        if (!frame.empty() && !faceCascade.empty()) {
            std::vector<cv::Rect> faces;
            cv::Mat gray;
            cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
            cv::equalizeHist(gray, gray);
            faceCascade.detectMultiScale(gray, faces);
            for (const auto& f : faces) {
                cv::rectangle(frame, f, cv::Scalar(255,0,0), 2);
                if (!eyeCascade.empty()) {
                    cv::Mat faceROI = gray(f);
                    std::vector<cv::Rect> eyes;
                    eyeCascade.detectMultiScale(faceROI, eyes);
                    for (const auto& e : eyes) {
                        cv::Rect eyeRect(f.x + e.x, f.y + e.y, e.width, e.height);
                        cv::rectangle(frame, eyeRect, cv::Scalar(0,255,255), 2);
                    }
                }
            }
        }

        cv::imshow("ObjectDetection", frame);
        char c = (char)cv::waitKey(1);
        if (c == 27 || c == 'q') break;
    }

    return 0;
}
