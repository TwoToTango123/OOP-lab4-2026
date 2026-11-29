#include "device.h"

#include <cmath>
#include <iomanip>
#include <istream>
#include <limits>
#include <numbers>
#include <ostream>
#include <stdexcept>
#include <string>

static bool readLabel(std::istream& input, const std::string& expected) {
    std::string label;
    if (!(input >> label) || label != expected) {
        input.setstate(std::ios::failbit);
        return false;
    }
    return true;
}

double Device::frequency_ = 50.0;

void Device::setFrequency(double frequency) {
    if (!std::isfinite(frequency) || frequency <= 0.0) {
        throw std::invalid_argument("Frequency must be positive");
    }
    frequency_ = frequency;
}

double Device::frequency() {
    return frequency_;
}

Device::operator double() const {
    return metric();
}

std::ostream& operator<<(std::ostream& output, const Device& device) {
    device.print(output);
    return output;
}

std::istream& operator>>(std::istream& input, Device& device) {
    device.read(input);
    return input;
}

bool operator==(const Device& left, const Device& right) {
    return std::abs(left.metric() - right.metric()) < EPS;
}

Resistor::Resistor(double resistance, double tolerance)
    : resistance_(resistance), tolerance_(tolerance) {
    if (!std::isfinite(resistance) || resistance < 0.0 ||
        !std::isfinite(tolerance) || tolerance < 0.0 || tolerance > 100.0) {
        throw std::invalid_argument("Invalid resistance or tolerance");
    }
}

double Resistor::metric() const {
    return resistance_;
}

double Resistor::tolerance() const {
    return tolerance_;
}

Resistor* Resistor::clone() const {
    return new Resistor(*this);
}

void Resistor::print(std::ostream& output) const {
    const auto old_precision = output.precision();
    output << std::setprecision(std::numeric_limits<double>::max_digits10)
           << "Resistor: R= " << resistance_ << " tol= " << tolerance_
           << " % metric= " << metric();
    output.precision(old_precision);
}

void Resistor::read(std::istream& input) {
    double resistance, tolerance;
    input >> std::ws;
    if (input.peek() == 'R') {
        double printed_metric;
        if (!readLabel(input, "Resistor:") || !readLabel(input, "R=") ||
            !(input >> resistance) || !readLabel(input, "tol=") ||
            !(input >> tolerance) || !readLabel(input, "%") ||
            !readLabel(input, "metric=") || !(input >> printed_metric)) {
            return;
        }
    } else if (!(input >> resistance >> tolerance)) {
        return;
    }
    if (!std::isfinite(resistance) || resistance < 0.0 ||
        !std::isfinite(tolerance) || tolerance < 0.0 || tolerance > 100.0) {
        input.setstate(std::ios::failbit);
        return;
    }
    resistance_ = resistance;
    tolerance_ = tolerance;
}

Capacitor::Capacitor(double capacitance, bool polar)
    : capacitance_(capacitance), polar_(polar) {
    if (!std::isfinite(capacitance) || capacitance <= 0.0) {
        throw std::invalid_argument("Capacitance must be positive");
    }
}

double Capacitor::metric() const {
    return 1.0 / (2.0 * std::numbers::pi * frequency() * capacitance_);
}

bool Capacitor::isElectrolytic() const {
    return polar_;
}

Capacitor* Capacitor::clone() const {
    return new Capacitor(*this);
}

void Capacitor::print(std::ostream& output) const {
    const auto old_precision = output.precision();
    output << std::setprecision(std::numeric_limits<double>::max_digits10)
           << "Capacitor: C= " << capacitance_ << " F polar= " << (polar_ ? 1 : 0)
           << " metric= " << metric();
    output.precision(old_precision);
}

void Capacitor::read(std::istream& input) {
    double capacitance;
    int polar;
    input >> std::ws;
    if (input.peek() == 'C') {
        double printed_metric;
        if (!readLabel(input, "Capacitor:") || !readLabel(input, "C=") ||
            !(input >> capacitance) || !readLabel(input, "F") ||
            !readLabel(input, "polar=") || !(input >> polar) ||
            !readLabel(input, "metric=") || !(input >> printed_metric)) {
            return;
        }
    } else if (!(input >> capacitance >> polar)) {
        return;
    }
    if (!std::isfinite(capacitance) || capacitance <= 0.0) {
        input.setstate(std::ios::failbit);
        return;
    }
    capacitance_ = capacitance;
    polar_ = (polar != 0);
}

Inductor::Inductor(double inductance, bool air_core)
    : inductance_(inductance), air_core_(air_core) {
    if (!std::isfinite(inductance) || inductance < 0.0) {
        throw std::invalid_argument("Inductance must be nonnegative");
    }
}

double Inductor::metric() const {
    return 2.0 * std::numbers::pi * frequency() * inductance_;
}

bool Inductor::isAirCore() const {
    return air_core_;
}

Inductor* Inductor::clone() const {
    return new Inductor(*this);
}

void Inductor::print(std::ostream& output) const {
    const auto old_precision = output.precision();
    output << std::setprecision(std::numeric_limits<double>::max_digits10)
           << "Inductor: L= " << inductance_ << " H air_core= " << (air_core_ ? 1 : 0)
           << " metric= " << metric();
    output.precision(old_precision);
}

void Inductor::read(std::istream& input) {
    double inductance;
    int air_core;
    input >> std::ws;
    if (input.peek() == 'I') {
        double printed_metric;
        if (!readLabel(input, "Inductor:") || !readLabel(input, "L=") ||
            !(input >> inductance) || !readLabel(input, "H") ||
            !readLabel(input, "air_core=") || !(input >> air_core) ||
            !readLabel(input, "metric=") || !(input >> printed_metric)) {
            return;
        }
    } else if (!(input >> inductance >> air_core)) {
        return;
    }
    if (!std::isfinite(inductance) || inductance < 0.0) {
        input.setstate(std::ios::failbit);
        return;
    }
    inductance_ = inductance;
    air_core_ = (air_core != 0);
}
