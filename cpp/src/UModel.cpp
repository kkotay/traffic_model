#include "UModel.h"
#include <iomanip>

UModel::UModel(double interval, double size) : interval_(interval), size_(size) {}

void UModel::generate(double simulation_time, std::ostream& out) const {
    out << std::fixed << std::setprecision(6);
    double current_time = 0.0;
    out << current_time << "," << size_ << "\n";
    while (true) {
        current_time += interval_;
        if (current_time > simulation_time) break;
        out << current_time << "," << size_ << "\n";
    }
}