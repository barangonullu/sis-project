# Student Information System (SIS)

[![CI](https://github.com/barangonullu/sis-project/actions/workflows/ci.yml/badge.svg?branch=develop)](https://github.com/barangonullu/sis-project/actions/workflows/ci.yml)

A command-line Student Information System written in C++ that runs in Docker
containers and stores data in PostgreSQL. Developed as the individual term
project for the System Programming course.

## Features
- Add, list, update and delete student records (ID, name, surname, department, email)
- PostgreSQL access through libpqxx with transactions (commit/rollback)
- Input validation, error handling with clear messages and exit codes
- Logging of operations and errors
- Unit and integration tests (GoogleTest) and GitHub Actions CI
- Container orchestration with Bash scripts (no Docker Compose)

## Architecture
```
+----------------- private Docker network (sis-net) -----------------+
|  [ sis-app ]  --- SQL via libpqxx --->  [ sis-postgres ]            |
|  C++ CLI, custom Dockerfile             official postgres image     |
+-----------------------------------------------|---------------------+
                                       named volume (sis-pgdata)
```
- **sis-postgres**: official `postgres:latest` image, data stored in the `sis-pgdata` named volume, no ports published.
- **sis-app**: C++17 CLI built from a multi-stage Dockerfile. Each `./sis` command runs in a short-lived container on the private network.

## Tech Stack
C++17, CMake, libpqxx, PostgreSQL, Docker, Bash, GoogleTest, GitHub Actions

## Repository Layout
| Path | Purpose |
|------|---------|
| `src/`, `include/` | Application source and header files |
| `tests/unit/` | Unit tests (validation, argument parsing) |
| `tests/integration/` | Integration tests against PostgreSQL |
| `scripts/` | Orchestration scripts: start, stop, reset, status, push |
| `sis` | Wrapper that runs CLI commands in a container |
| `Dockerfile` | Multi-stage build of the application image |
| `.github/workflows/ci.yml` | GitHub Actions build and test pipeline |
| `.env.example` | Template for the environment settings |

## Quick Start
```bash
git clone https://github.com/barangonullu/sis-project.git
cd sis-project
cp .env.example .env
./scripts/start.sh

./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001

./scripts/stop.sh
```
See [INSTALL.md](INSTALL.md) for requirements and setup, and [MANUAL.md](MANUAL.md) for every command.

## Orchestration Scripts
| Script | What it does |
|--------|--------------|
| `scripts/start.sh` | Creates the network and volume, starts PostgreSQL, waits with `pg_isready`, builds the image and runs the app. Safe to run more than once. |
| `scripts/stop.sh` | Stops and removes the containers and the network. Keeps the data volume. |
| `scripts/status.sh` | Shows container, network, volume and image status. |
| `scripts/reset.sh` | Removes the containers, network and data volume (asks for confirmation, or `--force`). |
| `scripts/push.sh` | Builds the image and pushes a version tag and `latest` to Docker Hub. |

All scripts use `set -euo pipefail`, a `trap` handler, read settings from `.env` and pass ShellCheck.

## Testing
24 tests: 15 unit tests and 9 integration tests. Run them with `ctest`; see [INSTALL.md](INSTALL.md#running-the-tests).

## Continuous Integration
GitHub Actions runs on every push and pull request to `main` and `develop`: ShellCheck, CMake build, all tests against a PostgreSQL service container, and a Docker image build.

## Docker Hub
Application image: [barangonullu/sis-project-app](https://hub.docker.com/r/barangonullu/sis-project-app)

| Tag | Description |
|-----|-------------|
| `v1.0` | Final release |
| `latest` | Most recent release |
| `v0.2`, `v0.1` | Earlier development images |

```bash
docker pull barangonullu/sis-project-app:latest
```

## Documentation
- [INSTALL.md](INSTALL.md): installation and setup
- [MANUAL.md](MANUAL.md): user manual
- [Project Wiki](https://github.com/barangonullu/sis-project/wiki): architecture and weekly progress notes

## License
This project is licensed under the MIT License. See [LICENSE](LICENSE).
