# CrowdFlow

[![Engine CI](https://github.com/pratyushhh05/crowdflow/actions/workflows/engine-ci.yml/badge.svg?branch=main)](https://github.com/pratyushhh05/crowdflow/actions/workflows/engine-ci.yml)

CrowdFlow is a real-time crowd simulation and evacuation analysis platform currently under development. It is designed for creating 2D floor plans, simulating thousands of autonomous agents, analyzing congestion, comparing evacuation scenarios, and benchmarking computational performance.

> **Note:** Only repository initialization, the C++20 engine build foundation, and the initial GitHub Actions CI workflow definition (pending first GitHub Actions verification) are in place so far. The sections below describe the planned system unless explicitly noted otherwise. See [docs/development.md](docs/development.md) for build and CI instructions.

---

## Problem Statement

Evaluating how people move through buildings, transit hubs, or event venues during normal occupancy or emergency evacuations is difficult to reason about statically. Exit bottlenecks, corridor narrowing, and unexpected obstacles can significantly increase evacuation times.

CrowdFlow addresses this by pairing a standalone C++20 simulation engine with an interactive web application—making it possible to test floor plans under dynamic disruptions, inspect congestion patterns, compare scenarios side by side, and measure algorithmic and parallel performance rigorously.

---

## Project Objectives

- Build a **standalone, headless-capable C++20 simulation engine** that operates independently of the web stack for automated testing, reproducible experiments, and performance benchmarking.
- Implement **Dijkstra**, **A\***, and **multi-source flow-field** navigation alongside **spatial partitioning** and **collision avoidance**.
- Support reproducible simulations through fixed timesteps, explicit random seeds, deterministic update ordering and validated numerical tolerances.
- Establish verified **serial implementations** before introducing **OpenMP parallelization**, validating behavior against serial baselines and measuring genuine speedup.
- Deliver a self-contained, single-node full-stack application (**Spring Boot**, **PostgreSQL**, **React/TypeScript**, and **PixiJS**) without unnecessary distributed-systems complexity.

---

## Planned Features

### Simulation Engine (C++20)
- Standalone headless CLI/runner for tests, reproducible experiments, and repeatable benchmarks
- Grid environment representation and versioned scenario loading
- Fixed-timestep simulation loop with explicit seeds and deterministic update ordering
- Dijkstra's algorithm, A\* search, and multi-source flow-field navigation
- Spatial partitioning for neighbor queries and local collision avoidance
- Dynamic obstacles with runtime rerouting
- OpenMP parallelization and a quantitative benchmarking suite

### Backend & Persistence (Java 25 / Spring Boot / PostgreSQL)
- Simulation session management and REST APIs
- Local subprocess orchestration of the C++ engine via a versioned protocol
- Real-time simulation streaming over WebSockets
- PostgreSQL persistence for floor plans, scenarios, recordings, and scenario comparisons

### Visualization & Analysis (React / TypeScript / PixiJS)
- Interactive 2D floor plan editor (walls, exits, spawn zones, obstacles)
- Real-time 2D multi-agent canvas rendering with PixiJS
- Density and congestion heatmaps and evacuation analytics
- Simulation recording, timeline playback, and side-by-side scenario comparison
- Optional future 3D visualization

---

## Planned Technology Stack

| Layer | Planned Technologies |
| --- | --- |
| **Simulation Engine** | C++20, CMake, GoogleTest, OpenMP |
| **Backend** | Java 25 LTS, Spring Boot, REST, WebSockets |
| **Frontend** | React, TypeScript (strict mode), PixiJS |
| **Persistence** | PostgreSQL |
| **Tooling & CI/CD** | Docker Compose, GitHub Actions |
| **Target Compilers** | MSVC x64 (Windows) and GCC (Linux) |

---

## High-Level Architecture (Planned)

The C++20 engine is completely decoupled from rendering and web concerns. It can be executed directly in **standalone headless mode** (for unit/integration tests, reproducible experiments, and benchmarks) or driven by the Spring Boot backend via a versioned local subprocess protocol.

```mermaid
flowchart LR
    subgraph Client["Frontend (React + TypeScript + PixiJS)"]
        Editor["Floor Plan Editor"]
        Renderer["2D Agent & Heatmap Renderer"]
        Analytics["Playback & Scenario Comparison"]
    end

    subgraph Backend["Backend (Java 25 / Spring Boot)"]
        API["REST API & Session Manager"]
        WS["WebSocket Streamer"]
        Bridge["Subprocess Protocol Bridge"]
    end

    subgraph Storage["Persistence"]
        DB[("PostgreSQL")]
    end

    subgraph Engine["Standalone C++20 Simulation Engine"]
        Core["Fixed-Timestep Simulation Core"]
        Nav["Pathfinding & Flow Fields"]
        Crowd["Spatial Grid & Collision Avoidance"]
        OMP["OpenMP Parallel Execution"]
    end

    CLI["Headless CLI / Tests / Benchmarks"]

    Client <-->|"REST & WebSockets"| Backend
    API <--> DB
    Bridge <-->|"Versioned Local Subprocess Protocol"| Engine
    CLI -->|"Direct Headless Execution"| Engine
```

---

## Development Roadmap

- [x] Repository initialization
- [x] C++ engine foundation, CMake and GoogleTest
- [ ] Initial GitHub Actions CI
- [ ] Grid environment and scenario loading
- [ ] Dijkstra, A\* and flow-field pathfinding
- [ ] Serial multi-agent simulation
- [ ] Collision avoidance and spatial partitioning
- [ ] React and PixiJS visualization
- [ ] Interactive floor plan editor
- [ ] Spring Boot and WebSocket integration
- [ ] Dynamic obstacles and rerouting
- [ ] Heatmaps and analytics
- [ ] OpenMP parallelization and performance optimization
- [ ] PostgreSQL persistence, playback and comparison
- [ ] Comprehensive benchmarking and validation
- [ ] Docker deployment and final CI/CD
- [ ] Portfolio-ready release

---

## Current Development Status

- **Implemented:**
  - Repository setup (`AGENTS.md`, `README.md`, `.gitignore`, `.gitattributes`).
  - C++20 engine foundation: CMake build (`crowdflow_core` library, `crowdflow_engine` CLI, `crowdflow_tests`), GoogleTest/CTest integration, and a CLI that reports the engine version. Manually verified with MSVC 19.52 / CMake 4.3.1 on Windows and independently verified with GCC 14.2.0 / CMake 4.5.2 on Linux (including independent verification of the revised CMake warning expressions on a Linux/GCC review copy).
  - Initial GitHub Actions CI workflow (`.github/workflows/engine-ci.yml`, `Engine CI`) covering five automated engine jobs: Windows MSVC Debug/Release, Linux GCC Debug/Release, and Linux GCC Release with `BUILD_TESTING=OFF`. Automated CI verification on GitHub Actions is **pending** the first workflow run.
- **Not Yet Implemented:** Verified GitHub Actions CI execution on GitHub (pending first run), simulation functionality (grids, agents, pathfinding, collision avoidance, OpenMP), Spring Boot backend, React/PixiJS frontend, PostgreSQL schema, and Docker Compose configuration.
- **Next Milestone:** Complete GitHub Actions CI verification on the first pull request and merge, then implement grid environment and scenario loading.
