#include "device_collection.h"

#include <stdexcept>
#include <utility>

DeviceCollection::DeviceCollection(const DeviceCollection& other) {
    try {
        for (std::size_t i = 0; i < other.size_; ++i) {
            add(*other.data_[i]);
        }
    } catch (...) {
        clear();
        throw;
    }
}

DeviceCollection& DeviceCollection::operator=(const DeviceCollection& other) {
    if (this != &other) {
        DeviceCollection copy(other);
        *this = std::move(copy);
    }
    return *this;
}

DeviceCollection::DeviceCollection(DeviceCollection&& other) noexcept
    : data_(other.data_), size_(other.size_) {
    other.data_ = nullptr;
    other.size_ = 0;
}

DeviceCollection& DeviceCollection::operator=(DeviceCollection&& other) noexcept {
    if (this != &other) {
        clear();
        data_ = other.data_;
        size_ = other.size_;
        other.data_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

DeviceCollection::~DeviceCollection() {
    clear();
}

void DeviceCollection::add(const Device& device) {
    Device** new_data = new Device*[size_ + 1];
    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }
    try {
        new_data[size_] = device.clone();
    } catch (...) {
        delete[] new_data;
        throw;
    }
    delete[] data_;
    data_ = new_data;
    ++size_;
}

void DeviceCollection::remove(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Invalid device index");
    }
    delete data_[index];
    for (std::size_t i = index; i + 1 < size_; ++i) {
        data_[i] = data_[i + 1];
    }
    --size_;
}

void DeviceCollection::clear() {
    for (std::size_t i = 0; i < size_; ++i) {
        delete data_[i];
    }
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
}

std::size_t DeviceCollection::size() const {
    return size_;
}

Device& DeviceCollection::at(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Invalid device index");
    }
    return *data_[index];
}

const Device& DeviceCollection::at(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Invalid device index");
    }
    return *data_[index];
}

double DeviceCollection::totalMetric() const {
    double total = 0.0;
    for (std::size_t i = 0; i < size_; ++i) {
        total += data_[i]->metric();
    }
    return total;
}

TypeCounts DeviceCollection::countTypes() const {
    TypeCounts counts;
    for (std::size_t i = 0; i < size_; ++i) {
        if (dynamic_cast<const Resistor*>(data_[i]) != nullptr) {
            ++counts.resistors;
        }
        if (dynamic_cast<const Capacitor*>(data_[i]) != nullptr) {
            ++counts.capacitors;
        }
        if (dynamic_cast<const Inductor*>(data_[i]) != nullptr) {
            ++counts.inductors;
        }
    }
    return counts;
}
