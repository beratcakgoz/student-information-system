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
        DOCKER_NETWORK|DOCKER_VOLUME|DB_CONTAINER|APP_CONTAINER)
            export "$key=$value"
            ;;
    esac
done < .env

: "${DOCKER_NETWORK:?DOCKER_NETWORK is required}"
: "${DOCKER_VOLUME:?DOCKER_VOLUME is required}"
: "${DB_CONTAINER:?DB_CONTAINER is required}"
: "${APP_CONTAINER:?APP_CONTAINER is required}"

docker info >/dev/null

echo "Stopping Student Information System..."

remove_container() {
    local container_name="$1"

    if docker container inspect "$container_name" >/dev/null 2>&1; then
        if [[ "$(docker inspect --format '{{.State.Running}}' "$container_name")" == "true" ]]; then
            docker stop "$container_name"
        fi

        if docker container inspect "$container_name" >/dev/null 2>&1; then
            docker rm "$container_name"
        fi
    fi
}

remove_container "$APP_CONTAINER"
remove_container "$DB_CONTAINER"

if docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    docker network rm "$DOCKER_NETWORK"
fi

if docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1; then
    echo "Database volume has been preserved."
fi

echo "Student Information System stopped."
