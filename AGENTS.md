# CrowdFlow Engineering Guidelines

This document defines the architecture, coding standards, workflow rules, and scope constraints for **CrowdFlow**, a real-time crowd simulation and evacuation analysis platform.

## Project Overview

CrowdFlow enables users to design floor plans, simulate thousands of moving agents, analyze density and congestion, compare evacuation scenarios, and benchmark computational performance.

## Target Development Environment

- **OS & Shell:** Windows 11 with PowerShell (all repository commands must be PowerShell-compatible on Windows and portable to Linux CI)
- **C++ Toolchain:** MSVC x64 (19.52) and GCC compatibility, CMake 4.3.1, C++20, OpenMP
- **Backend Runtime:** Java 25 LTS (Spring Boot)
- **Frontend Runtime:** Node.js 24 (React, TypeScript, PixiJS)
- **Version Control:** Git and GitHub over SSH

## Planned Technology Stack

- **Simulation Engine:** C++20, CMake, GoogleTest, OpenMP
- **Backend:** Java 25, Spring Boot, REST, WebSockets
- **Frontend:** React, TypeScript (strict mode), PixiJS
- **Database:** PostgreSQL
- **Infrastructure & CI:** Docker Compose, GitHub Actions

## Architectural Principles & Constraints

1. **Standalone C++20 Engine (Headless-First):**
   - The C++ simulation engine must build and execute independently of both the backend and frontend.
   - The engine must support **standalone headless execution** for independent testing, reproducible experiments, and performance benchmarking.
2. **Separation of Simulation and Rendering:**
   - Core simulation state, pathfinding, and agent movement logic must never depend on rendering or UI code.
3. **Backend Integration Boundary:**
   - Spring Boot manages simulation sessions, scenario persistence, and client APIs.
   - Java initially communicates with the C++ engine through a local subprocess using an explicit, versioned protocol.
4. **Frontend Communication:**
   - The React/TypeScript frontend communicates exclusively with Spring Boot over REST and WebSockets.
5. **Persistence:**
   - PostgreSQL stores floor plans, scenarios, simulation metadata, recordings, and comparison records.
6. **Determinism & Reproducibility:**
   - Support reproducible runs through fixed simulation timesteps (`dt`), explicit random seeds, deterministic update ordering, and appropriate numerical tolerances.
7. **Serial Before Parallel:**
   - Establish, verify, and test clean serial implementations before introducing OpenMP parallelization.
   - Validate parallel behavior against serial baselines and measure actual speedup.
8. **Single-Node Scope:**
   - Keep CrowdFlow self-contained and single-node.
   - Do **not** introduce distributed computing, cluster management, remote workers, or microservices.

## Coding Standards

- **Modern C++20:** Follow RAII strictly; prefer standard library containers and value semantics; avoid unnecessary dynamic memory allocation in hot paths.
- **Clarity Over Cleverness:** Avoid premature optimization and overengineering. Use clear, meaningful names for types, variables, and functions.
- **Modular Layout:** Separate public headers from implementation files. Keep modules cohesive, maintainable, and unit-testable.
- **Compiler Portability:** Maintain clean builds with warnings enabled on both MSVC and GCC.
- **Build Configurations:** Use `Debug` builds for normal development and testing, and `Release` builds for performance benchmarking.
- **Simulation Units:** Use SI units consistently across the engine and scenarios—meters (`m`) for distance, seconds (`s`) for time, and meters per second (`m/s`) for velocity.
- **Error Handling & Input Validation:** Validate all external inputs (scenario files, configuration parameters, protocol messages, and API requests), emit clear error messages, and handle invalid scenarios gracefully.
- **Dependencies:** Avoid unnecessary third-party libraries. Pin exact versions for all third-party dependencies.
- **TypeScript:** Enable and enforce `strict` mode in all TypeScript code.
- **Testing:** Include automated tests (GoogleTest, JUnit/Spring tests, or frontend tests as applicable) with every major feature.
- **Honest Benchmarking:** Never fabricate performance metrics, speedup claims, or benchmark results. Only report measured outputs from actual runs.

## Development Workflow Rules

- **Milestone Discipline:** Implement only the milestone explicitly requested. Do not implement future milestones prematurely or generate speculative placeholder files.
- **Design First:** Explain architectural decisions before writing implementation code.
- **Algorithmic Clarity:** Explain key algorithms (e.g., Dijkstra, A*, flow fields, spatial partitioning, collision avoidance) along with their time and space complexity.
- **Beginner-Friendly Explanations:** Explain generated code clearly so each component is easy to understand, review, and discuss in technical interviews.
- **Small, Reviewable Changes:** Keep diffs focused and incremental.
- **Build & Verify:** Build and run tests for implemented code and report actual test outcomes and any errors encountered.
- **Git Hygiene:** Do **not** stage, commit, or push changes automatically unless explicitly instructed.
- **Preserve Local IDE Settings:** Do **not** modify `.vscode/` or personal IDE configuration files.
- **Documentation Sync:** Keep `README.md` and supporting docs synchronized with the actual codebase, clearly distinguishing planned functionality from implemented functionality.
