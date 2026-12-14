#!/usr/bin/env bash
# push.sh - Build the application image and push it to Docker Hub.
# Usage: ./scripts/push.sh <version>   (for example: ./scripts/push.sh v1.0)
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

log() { echo "[push] $*"; }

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

: "${IMAGE_NAME:?IMAGE_NAME is not set}"

VERSION="${1:-}"
if [[ ! "$VERSION" =~ ^v[0-9]+\.[0-9]+(\.[0-9]+)?$ ]]; then
    log "Usage: ./scripts/push.sh <version>   (for example v1.0)"
    exit 1
fi

DOCKER_CONFIG_FILE="${DOCKER_CONFIG:-$HOME/.docker}/config.json"
if ! grep -q "index.docker.io" "$DOCKER_CONFIG_FILE" 2>/dev/null; then
    log "Not logged in to Docker Hub. Run: docker login"
    exit 1
fi

main() {
    log "Building ${IMAGE_NAME}:${VERSION} and ${IMAGE_NAME}:latest"
    docker build --quiet -t "${IMAGE_NAME}:${VERSION}" -t "${IMAGE_NAME}:latest" "$PROJECT_ROOT" >/dev/null

    local tag
    for tag in "$VERSION" latest; do
        log "Pushing ${IMAGE_NAME}:${tag}"
        docker push --quiet "${IMAGE_NAME}:${tag}" >/dev/null
    done
    log "Done: https://hub.docker.com/r/${IMAGE_NAME}"
}

main
