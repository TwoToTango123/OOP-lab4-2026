#pragma once

#include "device.h"
#include <cstddef>

struct TypeCounts {
    std::size_t resistors = 0;
    std::size_t capacitors = 0;
    std::size_t inductors = 0;
};

class DeviceCollection {
public:
    DeviceCollection() = default;
    DeviceCollection(const DeviceCollection& other);
    DeviceCollection& operator=(const DeviceCollection& other);
    DeviceCollection(DeviceCollection&& other) noexcept;
    DeviceCollection& operator=(DeviceCollection&& other) noexcept;
    ~DeviceCollection();

    void add(const Device& device);
    bool remove(std::size_t index);
    void clear();
    std::size_t size() const;
    Device* at(std::size_t index);
    const Device* at(std::size_t index) const;
    double totalMetric() const;
    TypeCounts countTypes() const;

private:
    Device** data_ = nullptr;
    std::size_t size_ = 0;
};
