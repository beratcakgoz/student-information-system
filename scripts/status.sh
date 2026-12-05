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

echo "Student Information System Status"
echo

show_container_status() {
    local container_name="$1"
    local container_status

    if docker container inspect "$container_name" >/dev/null 2>&1; then
        container_status=$(docker inspect --format '{{.State.Status}}' "$container_name")
        echo "$container_name: $container_status"
    else
        echo "$container_name: not found"
    fi
}

echo "Containers:"
show_container_status "$APP_CONTAINER"
show_container_status "$DB_CONTAINER"

echo
echo "Network:"

if docker network inspect "$DOCKER_NETWORK" >/dev/null 2>&1; then
    echo "$DOCKER_NETWORK: available"
else
    echo "$DOCKER_NETWORK: not found"
fi

echo
echo "Volume:"

if docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1; then
    echo "$DOCKER_VOLUME: available"
else
    echo "$DOCKER_VOLUME: not found"
fi
