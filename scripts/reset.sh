#!/bin/bash
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")/.."

if [[ "${1:-}" == "--yes" && "$#" -eq 1 ]]; then
    :
elif (( $# == 0 )); then
    echo "WARNING: This will permanently delete the database volume."

    if [[ ! -t 0 ]]; then
        echo "Confirmation required. Use --yes to confirm." >&2
        exit 1
    fi

    read -r -p "Type yes to continue: " confirmation

    if [[ "$confirmation" != "yes" ]]; then
        echo "Reset cancelled."
        exit 0
    fi
else
    echo "Usage: ./scripts/reset.sh [--yes]" >&2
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
        DOCKER_VOLUME)
            export "$key=$value"
            ;;
    esac
done < .env

: "${DOCKER_VOLUME:?DOCKER_VOLUME is required}"

docker info >/dev/null

./scripts/stop.sh

if docker volume inspect "$DOCKER_VOLUME" >/dev/null 2>&1; then
    docker volume rm "$DOCKER_VOLUME"
    echo "Database volume removed."
else
    echo "Database volume does not exist."
fi

echo "Student Information System reset completed."
