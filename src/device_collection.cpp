#include "device_collection.h"

#include <utility>

DeviceCollection::DeviceCollection(const DeviceCollection& other) {
    DeviceCollection copy;
    for (std::size_t i = 0; i < other.size_; ++i) {
        copy.add(*other.data_[i]);
    }
    *this = std::move(copy);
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
    DeviceCollection expanded;
    expanded.data_ = new Device*[size_ + 1]{};
    expanded.size_ = size_ + 1;
    expanded.data_[size_] = device.clone();
    for (std::size_t i = 0; i < size_; ++i) {
        expanded.data_[i] = data_[i];
    }
    delete[] data_;
    data_ = expanded.data_;
    size_ = expanded.size_;
    expanded.data_ = nullptr;
    expanded.size_ = 0;
}

bool DeviceCollection::remove(std::size_t index) {
    if (index >= size_) {
        return false;
    }
    delete data_[index];
    for (std::size_t i = index; i + 1 < size_; ++i) {
        data_[i] = data_[i + 1];
    }
    --size_;
    return true;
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

Device* DeviceCollection::at(std::size_t index) {
    if (index >= size_) {
        return nullptr;
    }
    return data_[index];
}

const Device* DeviceCollection::at(std::size_t index) const {
    if (index >= size_) {
        return nullptr;
    }
    return data_[index];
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
