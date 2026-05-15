#ifndef POIMODEL_H
#define POIMODEL_H

#include "TrafficModel.h"
#include <random>

class PoiModel : public TrafficModel {
    double mean_interval_ = 0;
    double mean_size_ = 0;
    mutable std::mt19937 rng_;
  public:
    PoiModel(double, double);
    void generate(double, std::ostream&) const override;
};

#endif