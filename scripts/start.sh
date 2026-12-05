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
