#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <memory>
#include "UModel.h"
#include "PoiModel.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <param_file>" << std::endl;
        return 1;
    }
    std::ifstream paramFile(argv[1]);
    if (!paramFile) {
        std::cerr << "Cannot open file: " << argv[1] << std::endl;
        return 1;
    }
    std::string line;
    if (!std::getline(paramFile, line)) {
        std::cerr << "Missing simulation time" << std::endl;
        return 1;
    }
    double simulation_time;
    std::istringstream iss(line);
    if (!(iss >> simulation_time) || simulation_time < 0 || simulation_time > 3600) {
        std::cerr << "Invalid simulation time" << std::endl;
        return 1;
    }
    if (!std::getline(paramFile, line)) {
        std::cerr << "Missing model parameters" << std::endl;
        return 1;
    }

    std::istringstream issModel(line);
    std::string modelType;
    issModel >> modelType;
    if (modelType.back() == ':') modelType.pop_back();
    std::unique_ptr<TrafficModel> model;
    if (modelType == "equal") {
        double interval, size;
        if (!(issModel >> interval >> size)) {
            std::cerr << "Invalid parameters for uniform model" << std::endl;
            return 1;
        }
        if (interval <= 0 || size <= 0) {
            std::cerr << "Interval and size must be positive" << std::endl;
            return 1;
        }
        model = std::make_unique<UModel>(interval, size);
    } else if (modelType == "poisson") {
        double meanInterval, meanSize;
        if (!(issModel >> meanInterval >> meanSize)) {
            std::cerr << "Invalid parameters for Poisson model" << std::endl;
            return 1;
        }
        if (meanInterval <= 0 || meanSize <= 0) {
            std::cerr << "Mean interval and mean size must be positive" << std::endl;
            return 1;
        }
        model = std::make_unique<PoiModel>(meanInterval, meanSize);
    } else {
        std::cerr << "Unknown model: " << modelType << std::endl;
        return 1;
    }
    model->generate(simulation_time, std::cout);
    return 0;
}