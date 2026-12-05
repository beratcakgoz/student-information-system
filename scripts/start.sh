#!/bin/bash
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")/.."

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

echo "Starting Student Information System..."

if ! docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    docker network create --driver bridge "$DOCKER_NETWORK"
fi

if ! docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1; then
    docker volume create "$DOCKER_VOLUME"
fi

echo "Docker network and volume are ready."

: "${POSTGRES_IMAGE:?POSTGRES_IMAGE is required}"
: "${POSTGRES_DB:?POSTGRES_DB is required}"
: "${POSTGRES_USER:?POSTGRES_USER is required}"
: "${POSTGRES_PASSWORD:?POSTGRES_PASSWORD is required}"
: "${DB_CONTAINER:?DB_CONTAINER is required}"

if ! docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$DOCKER_NETWORK" \
        --mount "type=volume,source=$DOCKER_VOLUME,target=/var/lib/postgresql" \
        --env POSTGRES_DB \
        --env POSTGRES_USER \
        --env POSTGRES_PASSWORD \
        "$POSTGRES_IMAGE"
elif [[ "$(docker inspect --format '{{.State.Running}}' "$DB_CONTAINER")" != "true" ]]; then
    docker start "$DB_CONTAINER"
fi

echo "PostgreSQL container is running."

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
