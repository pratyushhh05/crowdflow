#include "crowdflow/core/Engine.hpp"

// CROWDFLOW_VERSION is provided by CMake from project(VERSION ...).
#ifndef CROWDFLOW_VERSION
#error "CROWDFLOW_VERSION must be defined by the build system"
#endif

namespace crowdflow {

std::string_view Engine::version() noexcept
{
    // A string literal has static storage duration, so the view never dangles.
    return CROWDFLOW_VERSION;
}

} // namespace crowdflow
