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

log "TODO: create network ${NETWORK_NAME} (idempotent)"
log "TODO: create volume ${VOLUME_NAME} (idempotent)"
log "TODO: start PostgreSQL container"
log "TODO: wait for database with pg_isready"
log "TODO: build application image"
log "TODO: run application container"
