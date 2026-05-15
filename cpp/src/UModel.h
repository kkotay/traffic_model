#ifndef UMODEL_H
#define UMODEL_H

#include "TrafficModel.h"

class UModel : public TrafficModel {
    double interval_ = 0;
    double size_ = 0;
  public:
    UModel(double, double);
    void generate(double, std::ostream&) const override;
};

#endif