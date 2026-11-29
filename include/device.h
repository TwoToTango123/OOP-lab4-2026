#pragma once

#include <iosfwd>

inline constexpr double EPS = 1e-6;

class Device {
public:
    virtual ~Device() = default;

    virtual double metric() const = 0;
    virtual void print(std::ostream& output) const = 0;
    virtual void read(std::istream& input) = 0;
    virtual Device* clone() const = 0;

    explicit operator double() const;
    static bool setFrequency(double frequency);
    static double frequency();

private:
    static double frequency_;
};

std::ostream& operator<<(std::ostream& output, const Device& device);
std::istream& operator>>(std::istream& input, Device& device);
bool operator==(const Device& left, const Device& right);

class Resistor : public Device {
public:
    Resistor(double resistance = 0.0, double tolerance = 0.0);
    double metric() const override;
    void print(std::ostream& output) const override;
    void read(std::istream& input) override;
    Resistor* clone() const override;
    double tolerance() const;

private:
    double resistance_;
    double tolerance_;
};

class Capacitor : public Device {
public:
    Capacitor(double capacitance = 1e-6, bool polar = false);
    double metric() const override;
    void print(std::ostream& output) const override;
    void read(std::istream& input) override;
    Capacitor* clone() const override;
    bool isElectrolytic() const;

private:
    double capacitance_;
    bool polar_;
};

class Inductor : public Device {
public:
    Inductor(double inductance = 0.0, bool air_core = false);
    double metric() const override;
    void print(std::ostream& output) const override;
    void read(std::istream& input) override;
    Inductor* clone() const override;
    bool isAirCore() const;

private:
    double inductance_;
    bool air_core_;
};
