#!/usr/bin/env bash
# start.sh - Start PostgreSQL and the SIS application containers.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

log() { echo "[start] $*"; }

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

require_docker() {
    if ! command -v docker >/dev/null 2>&1; then
        log "Docker is not installed or not in PATH"
        exit 1
    fi
}

create_network() {
    if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
        log "Network ${NETWORK_NAME} already exists"
    else
        docker network create --driver bridge "$NETWORK_NAME" >/dev/null
        log "Created network ${NETWORK_NAME}"
    fi
}

create_volume() {
    if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
        log "Volume ${VOLUME_NAME} already exists"
    else
        docker volume create "$VOLUME_NAME" >/dev/null
        log "Created volume ${VOLUME_NAME}"
    fi
}

main() {
    require_docker
    create_network
    create_volume
    log "TODO: start PostgreSQL container"
    log "TODO: wait for database with pg_isready"
    log "TODO: build application image"
    log "TODO: run application container"
}

main "$@"
