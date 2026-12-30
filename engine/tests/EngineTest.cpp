#include <crowdflow/core/Engine.hpp>

#include <gtest/gtest.h>

#include <charconv>
#include <cstddef>
#include <string_view>
#include <system_error>

#ifndef CROWDFLOW_EXPECTED_VERSION
#error "CROWDFLOW_EXPECTED_VERSION must be defined by the build system"
#endif

namespace {

// Returns true if `text` is a valid semantic-version numeric component:
// a non-empty run of decimal digits, without a sign, without leading zeros
// (except "0" itself), without trailing characters, and fitting in an
// unsigned int.
bool isVersionComponent(std::string_view text)
{
    if (text.empty()) {
        return false;
    }
    if (text.size() > 1 && text.front() == '0') {
        return false;
    }
    unsigned int value = 0;
    const char* const first = text.data();
    const char* const last = text.data() + text.size();
    const auto [end, error] = std::from_chars(first, last, value);
    return error == std::errc{} && end == last;
}

} // namespace

// The version reported by the library must be the one declared in
// project(VERSION ...) in engine/CMakeLists.txt.
TEST(EngineVersion, MatchesCMakeProjectVersion)
{
    EXPECT_EQ(crowdflow::Engine::version(), std::string_view{CROWDFLOW_EXPECTED_VERSION});
}

// The version must be exactly three dot-separated non-negative integers.
TEST(EngineVersion, FollowsMajorMinorPatchFormat)
{
    const std::string_view version = crowdflow::Engine::version();

    const std::size_t firstDot = version.find('.');
    ASSERT_NE(firstDot, std::string_view::npos) << "version: " << version;
    const std::size_t secondDot = version.find('.', firstDot + 1);
    ASSERT_NE(secondDot, std::string_view::npos) << "version: " << version;

    const std::string_view major = version.substr(0, firstDot);
    const std::string_view minor = version.substr(firstDot + 1, secondDot - firstDot - 1);
    const std::string_view patch = version.substr(secondDot + 1);

    EXPECT_TRUE(isVersionComponent(major)) << "major: '" << major << "'";
    EXPECT_TRUE(isVersionComponent(minor)) << "minor: '" << minor << "'";
    EXPECT_TRUE(isVersionComponent(patch)) << "patch: '" << patch << "' (no extra components or suffixes allowed)";
}
