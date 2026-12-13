#!/bin/bash
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")/.."

build_image=true

if [[ "${1:-}" == "--no-build" && "$#" -eq 1 ]]; then
    build_image=false
elif (( $# != 0 )); then
    echo "Usage: ./scripts/start.sh [--no-build]" >&2
    exit 1
fi

if ! command -v docker >/dev/null 2>&1; then
    echo "Docker is not installed." >&2
    exit 1
fi

if [[ ! -f .env ]]; then
    echo ".env file not found." >&2
    exit 1
fi

while IFS='=' read -r key value || [[ -n "$key" ]]; do
    case "$key" in
        POSTGRES_IMAGE|POSTGRES_DB|POSTGRES_USER|POSTGRES_PASSWORD|\
        DOCKER_NETWORK|DOCKER_VOLUME|DB_CONTAINER|APP_CONTAINER|APP_IMAGE)
            export "$key=$value"
            ;;
    esac
done < .env

: "${DOCKER_NETWORK:?DOCKER_NETWORK is required}"
: "${DOCKER_VOLUME:?DOCKER_VOLUME is required}"
: "${POSTGRES_IMAGE:?POSTGRES_IMAGE is required}"
: "${POSTGRES_DB:?POSTGRES_DB is required}"
: "${POSTGRES_USER:?POSTGRES_USER is required}"
: "${POSTGRES_PASSWORD:?POSTGRES_PASSWORD is required}"
: "${DB_CONTAINER:?DB_CONTAINER is required}"
: "${APP_IMAGE:?APP_IMAGE is required}"
: "${APP_CONTAINER:?APP_CONTAINER is required}"

docker info >/dev/null

network_created=false
db_created=false
db_started=false
app_created=false

cleanup() {
    local exit_code=$?

    if (( exit_code == 0 )); then
        return
    fi

    echo "Startup failed. Cleaning up..." >&2

    if [[ "$app_created" == "true" ]]; then
        docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
    fi

    if [[ "$db_created" == "true" ]]; then
        docker rm -f "$DB_CONTAINER" >/dev/null 2>&1 || true
    elif [[ "$db_started" == "true" ]]; then
        docker stop "$DB_CONTAINER" >/dev/null 2>&1 || true
    fi

    if [[ "$network_created" == "true" ]]; then
        docker network rm "$DOCKER_NETWORK" >/dev/null 2>&1 || true
    fi

    exit "$exit_code"
}

trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

echo "Starting Student Information System..."

if ! docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    docker network create --driver bridge "$DOCKER_NETWORK"
    network_created=true
fi

if ! docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1; then
    docker volume create "$DOCKER_VOLUME"
fi

echo "Docker network and volume are ready."

if ! docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker create \
        --name "$DB_CONTAINER" \
        --network "$DOCKER_NETWORK" \
        --mount "type=volume,source=$DOCKER_VOLUME,target=/var/lib/postgresql" \
        --env POSTGRES_DB \
        --env POSTGRES_USER \
        --env POSTGRES_PASSWORD \
        "$POSTGRES_IMAGE"

    db_created=true
    docker start "$DB_CONTAINER"
elif [[ "$(docker inspect --format '{{.State.Running}}' "$DB_CONTAINER")" != "true" ]]; then
    docker start "$DB_CONTAINER"
    db_started=true
fi

echo "Waiting for PostgreSQL to be ready..."

for ((attempt=1; attempt<=60; attempt++)); do
    if docker exec "$DB_CONTAINER" pg_isready \
        -h 127.0.0.1 \
        -U "$POSTGRES_USER" \
        -d "$POSTGRES_DB" >/dev/null 2>&1; then
        break
    fi

    if (( attempt == 60 )); then
        echo "PostgreSQL is not ready." >&2
        exit 1
    fi

    sleep 1
done

echo "PostgreSQL is ready."

mkdir -p logs

if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    if [[ "$(docker inspect --format '{{.State.Running}}' "$APP_CONTAINER")" == "true" ]]; then
        docker exec "$APP_CONTAINER" /app/build/sis init
        echo "Student Information System is already running."
        exit 0
    fi

    docker rm "$APP_CONTAINER"
fi

if [[ "$build_image" == "true" ]]; then
    echo "Building application image..."
    docker build -t "$APP_IMAGE" .
else
    docker image inspect "$APP_IMAGE" >/dev/null
    echo "Using existing application image."
fi

echo "Starting application container..."

docker create \
    --name "$APP_CONTAINER" \
    --network "$DOCKER_NETWORK" \
    --user "$(id -u):$(id -g)" \
    --mount "type=bind,source=$PWD/logs,target=/app/logs" \
    --env "DB_HOST=$DB_CONTAINER" \
    --env "DB_PORT=5432" \
    --env "SIS_LOG_FILE=/app/logs/sis.log" \
    --env POSTGRES_DB \
    --env POSTGRES_USER \
    --env POSTGRES_PASSWORD \
    "$APP_IMAGE" sleep infinity

app_created=true

docker start "$APP_CONTAINER"
docker exec "$APP_CONTAINER" /app/build/sis init

echo "Student Information System is running."
echo "Use ./sis --help for available commands."
