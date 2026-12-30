#include <crowdflow/core/Engine.hpp>

#include <cstdlib>
#include <iostream>

int main()
{
    std::cout << "CrowdFlow Simulation Engine v" << crowdflow::Engine::version() << '\n';
    return EXIT_SUCCESS;
}
