# Student Information System (SIS)

A command-line Student Information System written in C++ that runs in Docker
containers and stores data in PostgreSQL. Developed as the individual term
project for the System Programming course.

> **Status:** Week 2 - Docker image and Bash orchestration scripts are ready.

## Features (planned)
- Add, list, update and delete student records
- PostgreSQL access through libpqxx with transactions (commit/rollback)
- Input validation, error handling and logging
- Unit and integration tests
- Container orchestration with Bash scripts (no Docker Compose)

## Architecture
```
+----------------- private Docker network -----------------+
|  [ C++ CLI app ]  --- libpqxx --->  [ PostgreSQL ]        |
|  (custom Dockerfile)                (official image)      |
+-------------------------------------------|---------------+
                                    named volume (data)
```

## Tech Stack
C++17, CMake, libpqxx, PostgreSQL, Docker, Bash, GitHub Actions

## Repository Layout
| Path | Purpose |
|------|---------|
| `src/` | Application source code |
| `include/` | Header files |
| `tests/` | Unit and integration tests |
| `scripts/` | Orchestration scripts (start, stop, reset, status, push) |
| `docs/` | Additional documentation |

## Planned Usage
```bash
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001
./scripts/stop.sh
```

## Docker Hub
Application image: [barangonullu/sis-project-app](https://hub.docker.com/r/barangonullu/sis-project-app)

| Tag | Description |
|-----|-------------|
| `v0.1` | First image: build and container setup |
| `latest` | Most recent build |

```bash
docker pull barangonullu/sis-project-app:latest
```

## License
This project is licensed under the MIT License. See [LICENSE](LICENSE).
