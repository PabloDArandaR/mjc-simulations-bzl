#include <chrono>
#include <iostream>
#include <sim/MJCSimulationInstance.h>

int main() {
    std::cout << "We got here" << std::endl;
    auto instance = sim::MJCSimulationInstance("assets/franka_fr3/scene.xml");

    std::cout << "We got here" << std::endl;

    auto numOfB = instance.numberOfBodies();
    std::cout << "We got here" << std::endl;
    auto nob = instance.nameOfBodiesPtrs();
    std::cout << "We got here" << std::endl;

    std::cout << "Number of bodies is: " << numOfB << std::endl;
    instance.printAllBodyNames();

    instance.run(std::chrono::nanoseconds(1'000'000'000'00));
}
