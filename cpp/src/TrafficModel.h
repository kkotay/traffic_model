#ifndef TRAFFICMODEL_H
#define TRAFFICMODEL_H

#include <ostream>

class TrafficModel {
  public:
    virtual ~TrafficModel() = default;
    virtual void generate(double simulation_time, std::ostream& out) const = 0;
};

#endif