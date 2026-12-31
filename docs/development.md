# CrowdFlow Development Guide

This guide covers building, running and testing the **CrowdFlow C++20 simulation engine** (`engine/`).
Only the engine build foundation exists at this point; the backend, frontend and database are planned but not yet implemented.

> **Current scope:** the engine executable only reports its version. No simulation functionality exists yet.

---

## 1. Required Tools

### Windows (primary development environment)

| Tool | Version used | Notes |
| --- | --- | --- |
| Windows 11 + PowerShell | — | All commands below are PowerShell-compatible. |
| Visual Studio Build Tools 2026 | MSVC x64 19.52 | Workload: "Desktop development with C++". |
| CMake | 4.3.1 (minimum 3.25) | The `Visual Studio 18 2026` generator requires **CMake 4.2 or newer**. The CMake bundled with VS Build Tools 2026 satisfies this. |
| Git | any recent | |
| Network access | — | Only for the first configure with tests enabled (downloads GoogleTest). |

### Linux

| Tool | Version |
| --- | --- |
| GCC | 10 or newer recommended (verified with 14.2.0) |
| CMake | 3.25 or newer (verified with 4.5.2) |
| Make or Ninja | any recent |

### Verification status

| Platform | Toolchain | Verification type | Result |
| --- | --- | --- | --- |
| Windows 11 | MSVC 19.52, CMake 4.3.1, Visual Studio 18 2026 generator | Manual local verification | Debug/Release builds, 2/2 tests in each, `BUILD_TESTING=OFF` builds |
| Linux | GCC 14.2.0, CMake 4.5.2 | Manual independent verification | Debug/Release builds, 2/2 tests in each, expected CLI output, `BUILD_TESTING=OFF` Debug/Release builds (including revised CMake warning expressions) |
| GitHub Actions CI (`windows-2025-vs2026`) | MSVC x64, Visual Studio 18 2026 generator, CMake 4.2+ | Automated CI (`.github/workflows/engine-ci.yml`, pull request `#2`) | Debug and Release builds, CTest, and CLI smoke tests passed |
| GitHub Actions CI (`ubuntu-24.04`) | GCC / G++, Ninja, CMake | Automated CI (`.github/workflows/engine-ci.yml`, pull request `#2`) | Debug and Release builds, CTest, `BUILD_TESTING=OFF` Release build, and CLI smoke tests passed |

> **Note:** Automated GitHub-hosted execution of all five configurations in `Engine CI` succeeded on pull request `#2` (workflow run `#1`). The post-merge `push` workflow on `main` executes once the pull request is merged.

---

## 1a. Windows Developer Environment Setup

The repository does **not** ship any IDE configuration (`.vscode/` is git-ignored), so a fresh clone does not include a preconfigured terminal. Use one of the options below.

### Why a developer environment?

The Visual Studio generator locates MSVC on its own, so strictly speaking only `cmake` and `ctest` need to be reachable. A Visual Studio developer environment conveniently puts `cmake`, `ctest`, `cl` and `ninja` on `PATH` and sets the x64 compiler variables (also required if you ever use the Ninja or NMake generators).

### Option A: Developer PowerShell (simplest)

Open **Developer PowerShell for VS 2026** from the Start menu, then `cd` to the repository. By default it may target x86; that is fine for the Visual Studio generator because `-A x64` selects the platform explicitly.

### Option B: Initialize the x64 environment in any PowerShell session

```powershell
# Locate the newest Visual Studio / Build Tools installation
$vsPath = & "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -property installationPath

# Initialize an x64 developer environment in the current session
& "$vsPath\Common7\Tools\Launch-VsDevShell.ps1" -Arch amd64 -HostArch amd64 -SkipAutomaticLocation

# Check
cmake --version
cl
```

This affects only the current PowerShell session; no system-wide environment variables are changed.

### Option C: Call the bundled CMake directly

Without any environment setup, the CMake bundled with Visual Studio can be invoked by full path (adjust the edition folder, e.g. `BuildTools`, `Community`, `Professional`):

```powershell
& "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe" --version
```

`ctest.exe` is in the same folder. A standalone CMake 4.2+ installation from cmake.org also works.

### Optional: editor terminal profile

If you use VS Code or a VS Code-based IDE, you can add a terminal profile to your **own, local** `.vscode/settings.json` (not committed) that runs Option B automatically, for example:

```json
{
    "terminal.integrated.profiles.windows": {
        "VS x64 PowerShell": {
            "path": "powershell.exe",
            "args": ["-NoExit", "-Command",
                "& 'C:\\Program Files (x86)\\Microsoft Visual Studio\\18\\BuildTools\\Common7\\Tools\\Launch-VsDevShell.ps1' -Arch amd64 -HostArch amd64 -SkipAutomaticLocation"]
        }
    }
}
```

This is purely a convenience; nothing in the build depends on it.

---

## 2. Project Directory Structure

```text
crowdflow/
├── .github/
│   └── workflows/
│       └── engine-ci.yml             # GitHub Actions CI workflow (Engine CI)
├── AGENTS.md                         # Engineering guidelines
├── README.md                         # Project overview and status
├── docs/
│   └── development.md                # This guide
└── engine/                           # Standalone C++20 engine (CMake project root)
    ├── CMakeLists.txt                # Build definition for all engine targets
    ├── include/
    │   └── crowdflow/
    │       └── core/
    │           └── Engine.hpp        # Public API: crowdflow::Engine
    ├── src/
    │   ├── core/
    │   │   └── Engine.cpp            # Engine implementation
    │   └── main.cpp                  # Command-line entry point
    └── tests/
        └── EngineTest.cpp            # GoogleTest unit tests
```

Build output always goes to `build/` at the repository root (git-ignored). In-source builds (build directory equal to `engine/`) are rejected by `CMakeLists.txt`.

---

## 3. Build Targets

| Target | Type | Purpose |
| --- | --- | --- |
| `crowdflow_core` | Static library | Reusable engine implementation. Exposes `engine/include` as a public include directory and requires C++20 for all consumers. |
| `crowdflow_engine` | Executable | Command-line entry point. Links `crowdflow_core`. Currently prints the engine name and version. |
| `crowdflow_tests` | Executable | GoogleTest unit tests. Links `crowdflow_core` and `GTest::gtest_main`. Individual tests are registered with CTest. Only built when `BUILD_TESTING=ON`. |

```text
crowdflow_engine ──► crowdflow_core ◄── crowdflow_tests ──► GTest::gtest_main
```

---

## 4. CMake Configuration

Key settings in `engine/CMakeLists.txt`:

- **Minimum CMake 3.25** — oldest version supporting every feature used (notably `FetchContent_Declare(... SYSTEM)`).
- **Version 0.0.1** — declared once in `project(CrowdFlowEngine VERSION 0.0.1 ...)`. CMake passes it to `Engine.cpp` as the private compile definition `CROWDFLOW_VERSION`, which `crowdflow::Engine::version()` returns. This is the engine *release* version and is independent of any future backend/engine protocol version.
- **C++20, no compiler extensions** — `CMAKE_CXX_STANDARD 20`, `CMAKE_CXX_STANDARD_REQUIRED ON`, `CMAKE_CXX_EXTENSIONS OFF`.
- **Warnings** — applied only to CrowdFlow targets: `/W4 /permissive-` (MSVC), `-Wall -Wextra -Wpedantic` (GCC/Clang).
- **`BUILD_TESTING`** — standard CMake option from `include(CTest)`, default `ON`. When `OFF`, GoogleTest is not downloaded and `crowdflow_tests` is not created.
- **GoogleTest v1.17.0** — fetched with `FetchContent` from the official release asset and verified by SHA-256. Its headers are treated as system headers, `gtest_force_shared_crt` keeps MSVC runtime libraries consistent, and GoogleMock is disabled.
- **`CMAKE_BUILD_TYPE`** — for single-config generators (Makefiles, Ninja) it defaults to `Debug` when not specified. Visual Studio generators are multi-config and ignore it.

### Configure on Windows

Run from the repository root:

```powershell
cmake -S engine -B build/engine -G "Visual Studio 18 2026" -A x64
```

`-G` selects the Visual Studio 2026 generator; `-A x64` selects the 64-bit platform. One build directory holds both Debug and Release.

### Configure on Linux

Single-config generators need one build directory per configuration:

```bash
cmake -S engine -B build/engine-debug -DCMAKE_BUILD_TYPE=Debug
cmake -S engine -B build/engine-release -DCMAKE_BUILD_TYPE=Release
```

Add `-G Ninja` to use Ninja instead of Make. Do **not** pass `-A` on Linux.

---

## 5. Debug Build

Windows:

```powershell
cmake --build build/engine --config Debug
```

Linux:

```bash
cmake --build build/engine-debug --parallel
```

## 6. Release Build

Windows:

```powershell
cmake --build build/engine --config Release
```

Linux:

```bash
cmake --build build/engine-release --parallel
```

Use Debug for day-to-day development and testing; use Release for performance measurements.

---

## 7. Running the Executable

Windows:

```powershell
.\build\engine\Debug\crowdflow_engine.exe
.\build\engine\Release\crowdflow_engine.exe
```

Linux:

```bash
./build/engine-debug/crowdflow_engine
```

Expected output:

```text
CrowdFlow Simulation Engine v0.0.1
```

---

## 8. Running Automated Tests

Windows (the `-C` configuration argument is required for multi-config builds):

```powershell
ctest --test-dir build/engine -C Debug --output-on-failure --no-tests=error
ctest --test-dir build/engine -C Release --output-on-failure --no-tests=error
```

Linux:

```bash
ctest --test-dir build/engine-debug --output-on-failure --no-tests=error
```

`--no-tests=error` makes CTest fail if no tests are found, so a broken test registration cannot pass silently.

The test executable can also be run directly, e.g. to filter tests:

```powershell
.\build\engine\Debug\crowdflow_tests.exe --gtest_filter=EngineVersion.*
```

---

## 9. Building Without Tests

Use a separate build directory. No GoogleTest download occurs and no network access is needed.

Windows:

```powershell
cmake -S engine -B build/engine-notests -G "Visual Studio 18 2026" -A x64 -DBUILD_TESTING=OFF
cmake --build build/engine-notests --config Debug
cmake --build build/engine-notests --config Release
```

Linux:

```bash
cmake -S engine -B build/engine-notests -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build build/engine-notests --parallel
```

---

## 10. Continuous Integration

Automated compilation, unit testing and CLI smoke testing are defined in `.github/workflows/engine-ci.yml` under the workflow name **Engine CI**.

> **Verification:** All five GitHub-hosted CI configurations passed on pull request `#2` (workflow run `#1`). The post-merge `push` workflow on `main` runs upon merge.

### Automated Build Configurations

`Engine CI` runs five independent checks in parallel (`fail-fast: false` on every matrix so one failure does not cancel the others):

| Job | Runner | Compiler & Generator | Configuration | `BUILD_TESTING` | Verification Steps |
| --- | --- | --- | --- | --- | --- |
| `Windows MSVC (Debug)` | `windows-2025-vs2026` | MSVC x64, `Visual Studio 18 2026` (`-A x64`) | `Debug` | `ON` | Toolchain/CMake 4.2+ check, configure, build, CTest, CLI smoke test |
| `Windows MSVC (Release)` | `windows-2025-vs2026` | MSVC x64, `Visual Studio 18 2026` (`-A x64`) | `Release` | `ON` | Toolchain/CMake 4.2+ check, configure, build, CTest, CLI smoke test |
| `Linux GCC (Debug)` | `ubuntu-24.04` | GCC / G++, `Ninja` | `Debug` | `ON` | Toolchain check, configure, build, CTest, CLI smoke test |
| `Linux GCC (Release)` | `ubuntu-24.04` | GCC / G++, `Ninja` | `Release` | `ON` | Toolchain check, configure, build, CTest, CLI smoke test |
| `Linux GCC Release (No Tests)` | `ubuntu-24.04` | GCC / G++, `Ninja` | `Release` | `OFF` | Toolchain check, configure, verify GoogleTest not fetched and `crowdflow_tests` not generated, build, CLI smoke test |

### Workflow Triggers and Concurrency

- **Triggers:**
  - `pull_request` targeting `main` (without path filters initially).
  - `push` to `main`.
  - `workflow_dispatch` for manual runs from the GitHub Actions tab.
  - Ordinary pushes to feature branches with an open pull request trigger only `pull_request`, avoiding duplicate runs.
- **Concurrency:**
  - Runs are grouped by workflow and pull request number (or Git ref when not a pull request), so unrelated pull requests never cancel one another.
  - Superseded runs on the same pull request or non-`main` branch are cancelled automatically (`cancel-in-progress: true`).
  - On `main`, running jobs are not cancelled mid-flight (`cancel-in-progress: false`). Note that GitHub Actions concurrency still keeps at most one running and one pending run per concurrency group, so a newer pending run on `main` can replace an older pending run.
- **Security & dependencies:**
  - Runs with read-only permissions (`contents: read`), uses `pull_request` (never `pull_request_target`), requires no repository secrets, pins `actions/checkout` to an immutable commit SHA with `persist-credentials: false`, and preserves SHA-256 verification for GoogleTest in `engine/CMakeLists.txt`.
  - Dependency caching is intentionally omitted initially so baseline CI execution times can be measured first.

### Interpreting Failed Checks

When a check fails in a pull request, open the failing job in the GitHub **Checks** tab and inspect which step failed:

| Failing Step | Likely Cause |
| --- | --- |
| `Verify toolchain` / `Verify toolchain and CMake 4.2+` | Runner image change or missing compatible CMake/Visual Studio/GCC tooling. |
| `Configure` | CMake syntax/configuration error, incompatible generator flag, or GoogleTest download/SHA-256 checksum failure. |
| `Verify tests disabled and GoogleTest not fetched` | `BUILD_TESTING=OFF` accidentally fetched `_deps` or still defined the `crowdflow_tests` target. |
| `Build` | C++20 compilation or linker error, or a platform-specific issue (for example, MSVC vs. GCC headers or `/W4` vs. `-Wall -Wextra -Wpedantic` behavior). |
| `Test` | One or more GoogleTest assertions failed, or CTest found zero tests (`--no-tests=error`). Check the failing test output printed by `--output-on-failure`. |
| `Smoke test` / `Verify test binary absent and run smoke test` | `crowdflow_engine` exited non-zero, emitted stderr output, printed more or fewer than one line, or did not match `CrowdFlow Simulation Engine vMAJOR.MINOR.PATCH`. |

If only `Release` fails while `Debug` passes (or vice versa), look for optimization-sensitive undefined behavior, uninitialized variables, or code that relies on `assert()` side effects. If only one OS fails, look for compiler/standard-library header differences or Windows/POSIX path differences.

### Reproducing Equivalent Checks Locally

Run from the repository root using a clean build directory.

**Windows (MSVC x64, PowerShell):**

```powershell
# Configure once (multi-config generator)
cmake -S engine -B build/engine -G "Visual Studio 18 2026" -A x64

# Debug build, tests, and smoke check
cmake --build build/engine --config Debug --parallel
ctest --test-dir build/engine -C Debug --output-on-failure --no-tests=error
.\build\engine\Debug\crowdflow_engine.exe

# Release build, tests, and smoke check
cmake --build build/engine --config Release --parallel
ctest --test-dir build/engine -C Release --output-on-failure --no-tests=error
.\build\engine\Release\crowdflow_engine.exe
```

**Linux (GCC + Ninja, Bash):**

```bash
# Debug build, tests, and smoke check
cmake -S engine -B build/engine-debug -G Ninja -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Debug
cmake --build build/engine-debug --parallel
ctest --test-dir build/engine-debug --output-on-failure --no-tests=error
./build/engine-debug/crowdflow_engine

# Release build, tests, and smoke check
cmake -S engine -B build/engine-release -G Ninja -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release
cmake --build build/engine-release --parallel
ctest --test-dir build/engine-release --output-on-failure --no-tests=error
./build/engine-release/crowdflow_engine

# Release build without tests
cmake -S engine -B build/engine-notests -G Ninja -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build build/engine-notests --parallel
./build/engine-notests/crowdflow_engine
```

*(If `ninja` is not installed locally on Linux, omit `-G Ninja` to use the default `Unix Makefiles` generator.)*

---

## 11. Common Build Issues

| Symptom | Cause and fix |
| --- | --- |
| `cmake` is not recognized | CMake is not on `PATH`. See [Windows Developer Environment Setup](#1a-windows-developer-environment-setup): use Developer PowerShell for VS 2026, initialize the environment with `Launch-VsDevShell.ps1`, or call the bundled `cmake.exe` by full path. |
| `Could not create named generator Visual Studio 18 2026` | CMake older than 4.2. Use CMake 4.2+ (e.g. the one bundled with VS Build Tools 2026). |
| `Generator ... does not support platform specification` | `-A x64` was used with a non-Visual-Studio generator (NMake, Ninja, Makefiles). Pass `-G "Visual Studio 18 2026"` explicitly, or drop `-A`. |
| `Test not available without configuration` | On Visual Studio builds, pass `-C Debug` or `-C Release` to `ctest`. |
| `No tests were found!!!` | Tests were not built for that configuration (build it first) or `BUILD_TESTING=OFF`. |
| `LNK2038: mismatch detected for 'RuntimeLibrary'` | MSVC runtime mismatch with GoogleTest. `gtest_force_shared_crt` is set in `CMakeLists.txt`; reconfigure from a clean build directory if the cache is stale. |
| GoogleTest download fails or `HASH mismatch` | Network/proxy problem or corrupted download. Do **not** remove the checksum. Check connectivity and delete `build/engine/_deps`, then reconfigure. Use `-DBUILD_TESTING=OFF` to build offline. |
| `Does not match the generator used previously` | The build directory was configured with another generator. Delete that build directory and reconfigure. |
| `In-source builds are not supported` | Use `-B build/engine` (or another directory outside `engine/`). |
