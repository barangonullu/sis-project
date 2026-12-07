#!/usr/bin/env bash
# stop.sh - Stop and remove SIS containers and network (keeps the volume).
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

log() { echo "[stop] $*"; }

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        log "Failed with exit code ${exit_code}"
    fi
}
trap cleanup EXIT

if [[ ! -f "$ENV_FILE" ]]; then
    log "Missing .env file. Run: cp .env.example .env"
    exit 1
fi
# shellcheck source=/dev/null
source "$ENV_FILE"

: "${NETWORK_NAME:?NETWORK_NAME is not set}"
: "${VOLUME_NAME:?VOLUME_NAME is not set}"
: "${DB_CONTAINER:?DB_CONTAINER is not set}"
: "${APP_CONTAINER:?APP_CONTAINER is not set}"

require_docker() {
    if ! command -v docker >/dev/null 2>&1; then
        log "Docker is not installed or not in PATH"
        exit 1
    fi
}

remove_container() {
    local name="$1"
    if docker container inspect "$name" >/dev/null 2>&1; then
        # docker stop sends SIGTERM first, so PostgreSQL can shut down cleanly.
        docker stop "$name" >/dev/null
        docker rm "$name" >/dev/null
        log "Stopped and removed container ${name}"
    else
        log "Container ${name} does not exist"
    fi
}

remove_network() {
    if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
        docker network rm "$NETWORK_NAME" >/dev/null
        log "Removed network ${NETWORK_NAME}"
    else
        log "Network ${NETWORK_NAME} does not exist"
    fi
}

main() {
    require_docker
    remove_container "$APP_CONTAINER"
    remove_container "$DB_CONTAINER"
    remove_network
    log "Stopped. Database data is kept in volume ${VOLUME_NAME}"
}

main "$@"
