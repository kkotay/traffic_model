#include "PoiModel.h"
#include <iomanip>
#include <random>

PoiModel::PoiModel(double interval, double size) : mean_interval_(interval), mean_size_(size),
    rng_(std::random_device{}()) {}

void PoiModel::generate(double simulation_time, std::ostream& out) const {
    out << std::fixed << std::setprecision(6);
    std::exponential_distribution<double> intervalDist(1.0 / mean_interval_);
    std::exponential_distribution<double> sizeDist(1.0 / mean_size_);
    double current_time = 0.0;
    double first_size = sizeDist(rng_);
    out << current_time << "," << first_size << "\n";
    while (true) {
        double interval = intervalDist(rng_);
        current_time += interval;
        if (current_time > simulation_time) break;
        out << current_time << "," << sizeDist(rng_) << "\n";
    }
}