#!/bin/bash
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")/.."

if (( $# < 1 || $# > 2 )); then
    echo "Usage: ./scripts/push.sh DOCKERHUB_USERNAME [TAG]" >&2
    exit 1
fi

username="$1"
tag="${2:-latest}"

if [[ ! "$username" =~ ^[a-z0-9][a-z0-9_-]*$ ]]; then
    echo "Invalid Docker Hub username." >&2
    exit 1
fi

if [[ ! "$tag" =~ ^[A-Za-z0-9_][A-Za-z0-9_.-]{0,127}$ ]]; then
    echo "Invalid Docker image tag." >&2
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
        APP_IMAGE)
            export "$key=$value"
            ;;
    esac
done < .env

: "${APP_IMAGE:?APP_IMAGE is required}"

docker info >/dev/null
docker image inspect "$APP_IMAGE" >/dev/null

repository="$username/sis-project-app"

echo "Publishing $repository:$tag..."

docker tag "$APP_IMAGE" "$repository:$tag"
docker push "$repository:$tag"

if [[ "$tag" != "latest" ]]; then
    docker tag "$APP_IMAGE" "$repository:latest"
    docker push "$repository:latest"
fi

echo "Docker image publishing completed."
