#!/usr/bin/env bash
# start.sh - Start PostgreSQL and the SIS application containers.
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
ENV_FILE="${PROJECT_ROOT}/.env"

DB_IMAGE="postgres:latest"
DB_READY_TIMEOUT=30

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
: "${DB_CONTAINER:?DB_CONTAINER is not set}"
: "${APP_CONTAINER:?APP_CONTAINER is not set}"
: "${IMAGE_NAME:?IMAGE_NAME is not set}"
: "${IMAGE_TAG:?IMAGE_TAG is not set}"
: "${POSTGRES_USER:?POSTGRES_USER is not set}"
: "${POSTGRES_PASSWORD:?POSTGRES_PASSWORD is not set}"
: "${POSTGRES_DB:?POSTGRES_DB is not set}"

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

start_database() {
    local state
    state="$(docker inspect --format '{{.State.Status}}' "$DB_CONTAINER" 2>/dev/null || true)"

    case "$state" in
        running)
            log "Database container ${DB_CONTAINER} is already running"
            ;;
        "")
            docker run -d \
                --name "$DB_CONTAINER" \
                --network "$NETWORK_NAME" \
                -e POSTGRES_USER="$POSTGRES_USER" \
                -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
                -e POSTGRES_DB="$POSTGRES_DB" \
                -v "${VOLUME_NAME}:/var/lib/postgresql" \
                "$DB_IMAGE" >/dev/null
            log "Started database container ${DB_CONTAINER}"
            ;;
        *)
            docker start "$DB_CONTAINER" >/dev/null
            log "Restarted existing database container ${DB_CONTAINER} (was ${state})"
            ;;
    esac
}

wait_for_database() {
    log "Waiting for PostgreSQL (timeout ${DB_READY_TIMEOUT}s)"
    local elapsed=0
    until docker exec "$DB_CONTAINER" pg_isready -h localhost \
            -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; do
        if (( elapsed >= DB_READY_TIMEOUT )); then
            log "Database did not become ready in ${DB_READY_TIMEOUT}s"
            docker logs --tail 20 "$DB_CONTAINER" >&2 || true
            exit 1
        fi
        sleep 1
        elapsed=$((elapsed + 1))
    done
    log "Database is ready after ${elapsed}s"
}

build_app_image() {
    log "Building application image ${IMAGE_NAME}:${IMAGE_TAG}"
    docker build --quiet -t "${IMAGE_NAME}:${IMAGE_TAG}" "$PROJECT_ROOT" >/dev/null
    log "Image ${IMAGE_NAME}:${IMAGE_TAG} is ready"
}

run_app() {
    # The CLI is short-lived, so it is run once to verify that it starts
    # on the private network. Day-to-day commands go through ./sis.
    docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
    docker run --rm \
        --name "$APP_CONTAINER" \
        --network "$NETWORK_NAME" \
        --env-file "$ENV_FILE" \
        -e DB_HOST="$DB_CONTAINER" \
        "${IMAGE_NAME}:${IMAGE_TAG}"
    log "Application container ran successfully on ${NETWORK_NAME}"
}

main() {
    require_docker
    create_network
    create_volume
    start_database
    wait_for_database
    build_app_image
    run_app
    log "SIS is ready. Run commands with: ./sis <command>"
}

main "$@"
