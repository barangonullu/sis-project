# Installation

This guide sets up the Student Information System on Ubuntu.

## Requirements
| Software | Version used | Needed for |
|----------|--------------|------------|
| Ubuntu | 24.04 LTS | Host system |
| Docker | `docker.io` + `docker-buildx` | Running the containers (required) |
| Git | any recent version | Cloning the repository |
| g++ | 13 (C++17) | Building locally (optional) |
| CMake | 3.16 or newer | Building locally (optional) |
| libpqxx | 7.8 (`libpqxx-dev`) | Building locally (optional) |
| GoogleTest | `libgtest-dev` | Running the tests (optional) |
| ShellCheck | 0.9 | Checking the scripts (optional) |

Only Docker and Git are required to run the application. The other packages are needed to build and test the code outside Docker.

## 1. Install the packages
```bash
sudo apt update
sudo apt install -y git docker.io docker-buildx
sudo usermod -aG docker $USER
```
Log out and log in again so that the `docker` group takes effect. Check with:
```bash
docker run --rm hello-world
```

Optional, for local builds and tests:
```bash
sudo apt install -y build-essential cmake pkg-config libpqxx-dev libpq-dev libgtest-dev shellcheck
```

## 2. Get the code
```bash
git clone https://github.com/barangonullu/sis-project.git
cd sis-project
```

## 3. Configure the environment
```bash
cp .env.example .env
```
Edit `.env` and set your own `POSTGRES_PASSWORD`. The `.env` file is ignored by Git and must not be committed.

| Variable | Meaning |
|----------|---------|
| `POSTGRES_USER` | Database user |
| `POSTGRES_PASSWORD` | Database password |
| `POSTGRES_DB` | Database name |
| `DB_CONTAINER` | Name of the PostgreSQL container |
| `APP_CONTAINER` | Name of the application container |
| `NETWORK_NAME` | Private Docker network |
| `VOLUME_NAME` | Named volume for the database data |
| `IMAGE_NAME` | Application image name on Docker Hub |
| `IMAGE_TAG` | Image tag used by `start.sh` and `./sis` |

## 4. Start the system
```bash
./scripts/start.sh
```
The script creates the network and volume, starts PostgreSQL, waits until it accepts connections, builds the application image and runs the application once. It ends with:
```
[start] SIS is ready. Run commands with: ./sis <command>
```
Running `start.sh` again is safe: existing resources are detected and reused.

## 5. Check the installation
```bash
./scripts/status.sh
./sis list
```
`status.sh` should report the database as `running, accepting connections`.

## Building locally
```bash
cmake -B build
cmake --build build
```
The program is created at `build/sis`. It reads the database settings from environment variables, so day-to-day use goes through `./sis`.

## Running the tests
Unit tests (no database needed; the integration tests are skipped):
```bash
ctest --test-dir build --output-on-failure
```

All 24 tests against the running database. The database port is not published, so the tests connect to the container's address on the Docker network:
```bash
set -a; source .env; set +a
export DB_HOST="$(docker inspect -f '{{range .NetworkSettings.Networks}}{{.IPAddress}}{{end}}' sis-postgres)"
ctest --test-dir build --output-on-failure
```
The integration tests only use student IDs 900001 to 900099 and remove them afterwards, so existing records are not changed.

Check the scripts:
```bash
shellcheck scripts/*.sh sis
```

## Troubleshooting
| Problem | Solution |
|---------|----------|
| `permission denied` on `/var/run/docker.sock` | Add your user to the `docker` group and log in again (step 1). |
| `Missing .env file` | Run `cp .env.example .env` (step 3). |
| `Database did not become ready in 30s` | The script prints the last database log lines. Check them with `docker logs sis-postgres`. |
| `[sis] Database is not running` | Start the system with `./scripts/start.sh`. |
| `DEPRECATED: The legacy builder is deprecated` | Install BuildKit: `sudo apt install -y docker-buildx`. |
