#include "device_collection.h"

#include <gtest/gtest.h>
#include <limits>
#include <numbers>
#include <sstream>
#include <string>
#include <utility>

class ElectronicsTest : public testing::Test {
protected:
    void SetUp() override { Device::setFrequency(50.0); }
    void TearDown() override { Device::setFrequency(50.0); }
};

TEST_F(ElectronicsTest, ResistorMetric) {
    Resistor resistor(100.0, 5.0);
    EXPECT_DOUBLE_EQ(resistor.metric(), 100.0);
}

TEST_F(ElectronicsTest, CapacitorMetric) {
    Capacitor capacitor(1e-6, true);
    EXPECT_NEAR(capacitor.metric(), 3183.098861837907, EPS);
}

TEST_F(ElectronicsTest, InductorMetric) {
    Inductor inductor(0.1, true);
    EXPECT_NEAR(inductor.metric(), 31.415926535898, EPS);
}

TEST_F(ElectronicsTest, FrequencyChangesReactiveMetrics) {
    Resistor resistor(100, 5);
    Capacitor capacitor(1e-6);
    Inductor inductor(0.1);
    Device::setFrequency(100.0);
    EXPECT_DOUBLE_EQ(resistor.metric(), 100.0);
    EXPECT_NEAR(capacitor.metric(), 1591.549430918954, EPS);
    EXPECT_NEAR(inductor.metric(), 62.831853071796, EPS);
}

TEST_F(ElectronicsTest, ResistorTolerance) {
    DeviceCollection devices;
    devices.add(Resistor(100, 5));
    const auto* resistor = dynamic_cast<const Resistor*>(devices.at(0));
    ASSERT_NE(resistor, nullptr);
    EXPECT_DOUBLE_EQ(resistor->tolerance(), 5.0);
}

TEST_F(ElectronicsTest, CapacitorElectrolyticFlag) {
    DeviceCollection devices;
    devices.add(Capacitor(1e-6, true));
    const auto* capacitor = dynamic_cast<const Capacitor*>(devices.at(0));
    ASSERT_NE(capacitor, nullptr);
    EXPECT_TRUE(capacitor->isElectrolytic());
}

TEST_F(ElectronicsTest, InductorAirCoreFlag) {
    DeviceCollection devices;
    devices.add(Inductor(0.1, false));
    const auto* inductor = dynamic_cast<const Inductor*>(devices.at(0));
    ASSERT_NE(inductor, nullptr);
    EXPECT_FALSE(inductor->isAirCore());
}

TEST_F(ElectronicsTest, WrongDynamicCastReturnsNull) {
    Resistor resistor;
    Device* base = &resistor;
    EXPECT_EQ(dynamic_cast<Capacitor*>(base), nullptr);
    EXPECT_EQ(dynamic_cast<Inductor*>(base), nullptr);
}

TEST_F(ElectronicsTest, CollectionTotalMetric) {
    DeviceCollection devices;
    devices.add(Resistor(100, 5));
    devices.add(Capacitor(1e-6));
    devices.add(Inductor(0.1));
    EXPECT_EQ(devices.size(), 3u);
    EXPECT_NEAR(devices.totalMetric(), 3314.514788373805, EPS);
}

TEST_F(ElectronicsTest, CountsEveryType) {
    DeviceCollection devices;
    devices.add(Resistor(100, 5));
    devices.add(Capacitor(1e-6));
    devices.add(Resistor(200, 10));
    devices.add(Inductor(0.1));
    devices.add(Capacitor(2e-6, true));
    const TypeCounts counts = devices.countTypes();
    EXPECT_EQ(counts.resistors, 2u);
    EXPECT_EQ(counts.capacitors, 2u);
    EXPECT_EQ(counts.inductors, 1u);
}

TEST_F(ElectronicsTest, OutputContainsNamesAndFields) {
    std::ostringstream output;
    output << Resistor(100, 5) << '\n' << Capacitor(0.25, true)
           << '\n' << Inductor(0.5, false);
    const std::string text = output.str();
    EXPECT_NE(text.find("Resistor: R= 100 tol= 5 % metric= 100"), std::string::npos);
    EXPECT_NE(text.find("Capacitor: C= 0.25 F polar= 1"), std::string::npos);
    EXPECT_NE(text.find("Inductor: L= 0.5 H air_core= 0"), std::string::npos);
}

TEST_F(ElectronicsTest, ReadsResistor) {
    std::istringstream input("220 10");
    Resistor resistor;
    Device& base = resistor;
    ASSERT_TRUE(input >> base);
    EXPECT_DOUBLE_EQ(base.metric(), 220.0);
    const auto* typed = dynamic_cast<const Resistor*>(&base);
    ASSERT_NE(typed, nullptr);
    EXPECT_DOUBLE_EQ(typed->tolerance(), 10.0);
}

TEST_F(ElectronicsTest, ReadsCapacitorAndNormalizesFlag) {
    std::istringstream input("0.000001 -3");
    Capacitor capacitor;
    ASSERT_TRUE(input >> capacitor);
    EXPECT_NEAR(capacitor.metric(), 3183.098861837907, EPS);
    const Device& base = capacitor;
    const auto* typed = dynamic_cast<const Capacitor*>(&base);
    ASSERT_NE(typed, nullptr);
    EXPECT_TRUE(typed->isElectrolytic());
}

TEST_F(ElectronicsTest, ReadsInductorAndNormalizesFlag) {
    std::istringstream input("0.1 2");
    Inductor inductor;
    ASSERT_TRUE(input >> inductor);
    EXPECT_NEAR(inductor.metric(), 31.415926535898, EPS);
    const Device& base = inductor;
    const auto* typed = dynamic_cast<const Inductor*>(&base);
    ASSERT_NE(typed, nullptr);
    EXPECT_TRUE(typed->isAirCore());
}

TEST_F(ElectronicsTest, PrintedObjectsCanBeReadBack) {
    Resistor resistor(123.456789012345, 2.5), read_resistor;
    Capacitor capacitor(1.23456789012345e-6, true), read_capacitor;
    Inductor inductor(0.123456789012345, true), read_inductor;
    std::stringstream stream;
    stream << resistor << '\n' << capacitor << '\n' << inductor;
    ASSERT_TRUE(stream >> read_resistor >> read_capacitor >> read_inductor);
    EXPECT_DOUBLE_EQ(read_resistor.metric(), resistor.metric());
    EXPECT_DOUBLE_EQ(read_capacitor.metric(), capacitor.metric());
    EXPECT_DOUBLE_EQ(read_inductor.metric(), inductor.metric());
    std::ostringstream restored;
    restored << read_resistor << '\n' << read_capacitor << '\n' << read_inductor;
    EXPECT_EQ(restored.str(), stream.str());
}

TEST_F(ElectronicsTest, InvalidInputDoesNotChangeObject) {
    Resistor resistor(100, 5);
    Capacitor capacitor(1e-6);
    Inductor inductor(0.1);
    std::istringstream bad_resistor("-10 5"), bad_capacitor("0 1"), bad_inductor("-1 0");
    EXPECT_FALSE(bad_resistor >> resistor);
    EXPECT_FALSE(bad_capacitor >> capacitor);
    EXPECT_FALSE(bad_inductor >> inductor);
    EXPECT_DOUBLE_EQ(resistor.metric(), 100.0);
    EXPECT_NEAR(capacitor.metric(), 3183.098861837907, EPS);
    EXPECT_NEAR(inductor.metric(), 31.415926535898, EPS);
}

TEST_F(ElectronicsTest, IncompleteAndMalformedInputFails) {
    Resistor resistor(100, 5);
    std::istringstream incomplete("200"), malformed("Resistor: X= 200 tol= 5 % metric= 200");
    EXPECT_FALSE(incomplete >> resistor);
    EXPECT_FALSE(malformed >> resistor);
    EXPECT_DOUBLE_EQ(resistor.metric(), 100.0);
}

TEST_F(ElectronicsTest, EqualityUsesMetricAndEpsilon) {
    Resistor first(100, 5), near(100 + EPS / 2, 10), far(100 + 2 * EPS, 5);
    EXPECT_TRUE(first == near);
    EXPECT_FALSE(first == far);
    Inductor inductor(100.0 / (2.0 * std::numbers::pi * Device::frequency()));
    EXPECT_TRUE(first == inductor);
}

TEST_F(ElectronicsTest, ExplicitDoubleConversion) {
    Capacitor capacitor(1e-6);
    const Device& base = capacitor;
    EXPECT_DOUBLE_EQ(static_cast<double>(base), base.metric());
}

TEST_F(ElectronicsTest, ZeroAndNegativeParameters) {
    EXPECT_DOUBLE_EQ(Resistor().metric(), 0.0);
    EXPECT_DOUBLE_EQ(Inductor().metric(), 0.0);
    EXPECT_DOUBLE_EQ(Resistor(-1, 5).metric(), 0.0);
    EXPECT_DOUBLE_EQ(Inductor(-1).metric(), 0.0);
    EXPECT_NEAR(Capacitor(0).metric(), 3183.098861837907, EPS);
    EXPECT_NEAR(Capacitor(-1).metric(), 3183.098861837907, EPS);
    std::ostringstream output;
    output << Resistor(1, -1) << '\n' << Resistor(1, 101);
    EXPECT_EQ(output.str(), "Resistor: R= 1 tol= 0 % metric= 1\nResistor: R= 1 tol= 0 % metric= 1");
}

TEST_F(ElectronicsTest, InvalidFrequencyAndNonfiniteFields) {
    EXPECT_FALSE(Device::setFrequency(0));
    EXPECT_FALSE(Device::setFrequency(-1));
    EXPECT_FALSE(Device::setFrequency(std::numeric_limits<double>::infinity()));
    EXPECT_FALSE(Device::setFrequency(std::numeric_limits<double>::quiet_NaN()));
    EXPECT_DOUBLE_EQ(Resistor(std::numeric_limits<double>::infinity(), 5).metric(), 0.0);
    EXPECT_DOUBLE_EQ(Inductor(std::numeric_limits<double>::quiet_NaN()).metric(), 0.0);
    EXPECT_NEAR(Capacitor(std::numeric_limits<double>::quiet_NaN()).metric(), 3183.098861837907, EPS);
    EXPECT_DOUBLE_EQ(Device::frequency(), 50.0);
    EXPECT_TRUE(Device::setFrequency(100.0));
    EXPECT_DOUBLE_EQ(Device::frequency(), 100.0);
}

TEST_F(ElectronicsTest, EmptyCollection) {
    const DeviceCollection devices;
    EXPECT_EQ(devices.size(), 0u);
    EXPECT_DOUBLE_EQ(devices.totalMetric(), 0.0);
    const TypeCounts counts = devices.countTypes();
    EXPECT_EQ(counts.resistors + counts.capacitors + counts.inductors, 0u);
    EXPECT_EQ(devices.at(0), nullptr);
}

TEST_F(ElectronicsTest, AddStoresAnIndependentCopy) {
    Resistor resistor(100, 5);
    DeviceCollection devices;
    devices.add(resistor);
    std::istringstream input("200 10");
    ASSERT_TRUE(input >> resistor);
    EXPECT_DOUBLE_EQ(devices.at(0)->metric(), 100.0);
    EXPECT_NE(devices.at(0), &resistor);
    devices.add(*devices.at(0));
    EXPECT_EQ(devices.size(), 2u);
    EXPECT_NE(devices.at(0), devices.at(1));
    EXPECT_DOUBLE_EQ(devices.totalMetric(), 200.0);
}

TEST_F(ElectronicsTest, RemovesAndClearsObjects) {
    DeviceCollection devices;
    devices.add(Resistor(100, 5));
    devices.add(Capacitor(1e-6));
    devices.add(Inductor(0.1));
    EXPECT_TRUE(devices.remove(1));
    EXPECT_EQ(devices.size(), 2u);
    EXPECT_NEAR(devices.totalMetric(), 131.415926535898, EPS);
    EXPECT_EQ(devices.countTypes().capacitors, 0u);
    EXPECT_FALSE(devices.remove(2));
    EXPECT_EQ(devices.at(2), nullptr);
    devices.clear();
    devices.clear();
    EXPECT_EQ(devices.size(), 0u);
    EXPECT_FALSE(devices.remove(0));
    devices.add(Resistor(7, 1));
    EXPECT_DOUBLE_EQ(devices.totalMetric(), 7.0);
    EXPECT_TRUE(devices.remove(0));
    EXPECT_EQ(devices.at(0), nullptr);
}

TEST_F(ElectronicsTest, CopyConstructorCopiesObjectsDeeply) {
    DeviceCollection original;
    original.add(Resistor(100, 5));
    original.add(Capacitor(1e-6, true));
    original.add(Inductor(0.1, true));
    DeviceCollection copy(original);
    EXPECT_NE(copy.at(0), original.at(0));
    original.clear();
    EXPECT_EQ(copy.size(), 3u);
    EXPECT_NEAR(copy.totalMetric(), 3314.514788373805, EPS);
    EXPECT_EQ(copy.countTypes().capacitors, 1u);
    EXPECT_EQ(copy.countTypes().inductors, 1u);
}

TEST_F(ElectronicsTest, CopyAssignmentReplacesOldObjects) {
    DeviceCollection original, copy;
    original.add(Resistor(100, 5));
    copy.add(Inductor(0.1));
    copy = original;
    EXPECT_NE(copy.at(0), original.at(0));
    original.clear();
    EXPECT_EQ(copy.size(), 1u);
    EXPECT_DOUBLE_EQ(copy.totalMetric(), 100.0);
    copy = copy;
    EXPECT_DOUBLE_EQ(copy.totalMetric(), 100.0);
}

TEST_F(ElectronicsTest, MoveConstructorTransfersOwnership) {
    DeviceCollection original;
    original.add(Resistor(100, 5));
    const Device* address = original.at(0);
    DeviceCollection moved(std::move(original));
    EXPECT_EQ(original.size(), 0u);
    EXPECT_EQ(moved.at(0), address);
    original.add(Inductor(0.1));
    EXPECT_EQ(original.size(), 1u);
}

TEST_F(ElectronicsTest, MoveAssignmentTransfersOwnership) {
    DeviceCollection original, moved;
    original.add(Resistor(100, 5));
    moved.add(Capacitor(1e-6));
    const Device* address = original.at(0);
    moved = std::move(original);
    EXPECT_EQ(original.size(), 0u);
    EXPECT_EQ(moved.size(), 1u);
    EXPECT_EQ(moved.at(0), address);
    DeviceCollection& same = moved;
    moved = std::move(same);
    EXPECT_DOUBLE_EQ(moved.totalMetric(), 100.0);
}

// Счётчик позволяет увидеть вызов деструктора наследника через Device*.
class CountingResistor : public Resistor {
public:
    explicit CountingResistor(int& destroyed) : destroyed_(destroyed) {}
    ~CountingResistor() override { ++destroyed_; }
    CountingResistor* clone() const override { return new CountingResistor(*this); }
private:
    int& destroyed_;
};

TEST_F(ElectronicsTest, VirtualDestructorWorksThroughBasePointer) {
    int destroyed = 0;
    Device* device = new CountingResistor(destroyed);
    delete device;
    EXPECT_EQ(destroyed, 1);
    CountingResistor original(destroyed);
    {
        DeviceCollection devices;
        devices.add(original);
        devices.add(original);
        devices.add(original);
        devices.remove(1);
        EXPECT_EQ(destroyed, 2);
    }
    EXPECT_EQ(destroyed, 4);
}
