#!/usr/bin/env bash
# reset.sh - Remove SIS containers, network and the data volume.
# Usage: ./scripts/reset.sh [--force]
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

log() { echo "[reset] $*"; }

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

: "${VOLUME_NAME:?VOLUME_NAME is not set}"

FORCE=false
case "${1:-}" in
    --force|-f) FORCE=true ;;
    "") ;;
    *)
        log "Usage: ./scripts/reset.sh [--force]"
        exit 1
        ;;
esac

confirm() {
    if [[ "$FORCE" == true ]]; then
        return 0
    fi
    if [[ ! -t 0 ]]; then
        log "Not running interactively. Use --force to reset without a prompt."
        exit 1
    fi
    local answer
    read -r -p "[reset] This deletes all student data in volume ${VOLUME_NAME}. Continue? [y/N] " answer
    [[ "$answer" == "y" || "$answer" == "Y" ]]
}

remove_volume() {
    if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
        docker volume rm "$VOLUME_NAME" >/dev/null
        log "Removed volume ${VOLUME_NAME}"
    else
        log "Volume ${VOLUME_NAME} does not exist"
    fi
}

main() {
    if ! confirm; then
        log "Cancelled. Nothing was removed."
        exit 0
    fi
    "${SCRIPT_DIR}/stop.sh"
    remove_volume
    log "Reset complete. Run ./scripts/start.sh to start with an empty database."
}

main
