#pragma once

#include <string_view>

namespace crowdflow {

// Entry point of the CrowdFlow simulation engine.
//
// At this milestone the engine owns no resources and only exposes build
// information. Simulation state will be added in later milestones.
class Engine {
public:
    // Engine release version in "MAJOR.MINOR.PATCH" form, taken from the
    // CMake project version at build time. This is the engine release
    // version only; it is independent of any future backend/engine
    // communication protocol version.
    [[nodiscard]] static std::string_view version() noexcept;
};

} // namespace crowdflow
