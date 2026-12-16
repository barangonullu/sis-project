#!/usr/bin/env bash
# status.sh - Show the status of SIS containers, network, volume and image.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        echo "[status] Failed with exit code ${exit_code}"
    fi
}
trap cleanup EXIT

if [[ ! -f "$ENV_FILE" ]]; then
    echo "[status] Missing .env file. Run: cp .env.example .env"
    exit 1
fi
# shellcheck source=/dev/null
source "$ENV_FILE"

: "${NETWORK_NAME:?NETWORK_NAME is not set}"
: "${VOLUME_NAME:?VOLUME_NAME is not set}"
: "${DB_CONTAINER:?DB_CONTAINER is not set}"
: "${APP_CONTAINER:?APP_CONTAINER is not set}"
: "${IMAGE_NAME:?IMAGE_NAME is not set}"
: "${IMAGE_TAG:?IMAGE_TAG is not set}"
: "${POSTGRES_USER:?POSTGRES_USER is not set}"
: "${POSTGRES_DB:?POSTGRES_DB is not set}"

row() { printf '  %-40s %s\n' "$1" "$2"; }

container_state() {
    local state
    state="$(docker inspect --format '{{.State.Status}}' "$1" 2>/dev/null || true)"
    echo "${state:-not created}"
}

show_containers() {
    echo "Containers:"
    local db_state
    db_state="$(container_state "$DB_CONTAINER")"
    if [[ "$db_state" == "running" ]]; then
        if docker exec "$DB_CONTAINER" pg_isready -h localhost \
                -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
            db_state="running, accepting connections"
        else
            db_state="running, not ready yet"
        fi
    fi
    row "$DB_CONTAINER" "$db_state"
    row "$APP_CONTAINER" "$(container_state "$APP_CONTAINER") (short-lived, started by ./sis)"
}

show_network() {
    echo "Network:"
    if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
        row "$NETWORK_NAME" "present"
    else
        row "$NETWORK_NAME" "missing"
    fi
}

show_volume() {
    echo "Volume:"
    if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
        row "$VOLUME_NAME" "present"
    else
        row "$VOLUME_NAME" "missing"
    fi
}

show_image() {
    echo "Image:"
    if docker image inspect "${IMAGE_NAME}:${IMAGE_TAG}" >/dev/null 2>&1; then
        row "${IMAGE_NAME}:${IMAGE_TAG}" "present"
    else
        row "${IMAGE_NAME}:${IMAGE_TAG}" "missing (run ./scripts/start.sh)"
    fi
}

main() {
    if ! command -v docker >/dev/null 2>&1; then
        echo "[status] Docker is not installed or not in PATH"
        exit 1
    fi
    show_containers
    show_network
    show_volume
    show_image
}

main "$@"
