#include "device_collection.h"

#include <exception>
#include <iostream>

int main() {
    try {
        double frequency;
        int count;
        std::cout << "Частота f (Гц): ";
        if (!(std::cin >> frequency)) {
            std::cerr << "Ошибка ввода частоты\n";
            return 1;
        }
        Device::setFrequency(frequency);
        std::cout << "Количество приборов: ";
        if (!(std::cin >> count) || count < 0) {
            std::cerr << "Некорректное количество приборов\n";
            return 1;
        }

        DeviceCollection devices;
        std::cout << "Типы: 1 — Resistor (R tol), 2 — Capacitor (C polar), "
                     "3 — Inductor (L air_core)\n";
        for (int i = 0; i < count; ++i) {
            int type;
            std::cout << "Прибор " << i + 1 << ": ";
            if (!(std::cin >> type)) {
                std::cerr << "Ошибка ввода типа\n";
                return 1;
            }
            if (type == 1) {
                Resistor device;
                if (!(std::cin >> device)) {
                    std::cerr << "Некорректные параметры резистора\n";
                    return 1;
                }
                devices.add(device);
            } else if (type == 2) {
                Capacitor device;
                if (!(std::cin >> device)) {
                    std::cerr << "Некорректные параметры конденсатора\n";
                    return 1;
                }
                devices.add(device);
            } else if (type == 3) {
                Inductor device;
                if (!(std::cin >> device)) {
                    std::cerr << "Некорректные параметры катушки\n";
                    return 1;
                }
                devices.add(device);
            } else {
                std::cerr << "Неизвестный тип прибора\n";
                return 1;
            }
        }

        std::cout << "\nf = " << Device::frequency() << " Гц; metric — в Омах\n";
        for (std::size_t i = 0; i < devices.size(); ++i) {
            const Device& device = devices.at(i);
            std::cout << device << '\n';
            if (const auto* resistor = dynamic_cast<const Resistor*>(&device)) {
                std::cout << "Допуск: " << resistor->tolerance() << "%\n";
            }
            if (const auto* capacitor = dynamic_cast<const Capacitor*>(&device)) {
                std::cout << "Электролитический: " << capacitor->isElectrolytic() << '\n';
            }
            if (const auto* inductor = dynamic_cast<const Inductor*>(&device)) {
                std::cout << "Воздушный сердечник: " << inductor->isAirCore() << '\n';
            }
        }
        const TypeCounts counts = devices.countTypes();
        std::cout << "Суммарная метрика: " << devices.totalMetric() << '\n'
                  << "Resistor: " << counts.resistors << '\n'
                  << "Capacitor: " << counts.capacitors << '\n'
                  << "Inductor: " << counts.inductors << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
