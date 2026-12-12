#!/bin/bash
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")/.."

if ! command -v docker >/dev/null 2>&1; then
    echo "Docker is not installed." >&2
    exit 1
fi

docker info >/dev/null

suffix="$(date +%s)-$$-$RANDOM"

test_image="sis-project-app:tests-$suffix"
test_network="sis-tests-network-$suffix"
test_container="sis-tests-db-$suffix"
test_volume="sis-tests-volume-$suffix"

image_created=false
network_created=false
container_created=false
volume_created=false

cleanup() {
    local result=$?

    trap - EXIT

    echo "Cleaning up test resources..."

    if [[ "$container_created" == "true" ]]; then
        docker rm -f "$test_container" >/dev/null || result=1
    fi

    if [[ "$volume_created" == "true" ]]; then
        docker volume rm "$test_volume" >/dev/null || result=1
    fi

    if [[ "$network_created" == "true" ]]; then
        docker network rm "$test_network" >/dev/null || result=1
    fi

    if [[ "$image_created" == "true" ]]; then
        docker image rm "$test_image" >/dev/null || result=1
    fi

    exit "$result"
}

trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

echo "Building application and test executables..."

docker build -t "$test_image" .

image_created=true

echo
echo "=== UNIT TESTS ==="

docker run --rm \
    --network none \
    "$test_image" \
    ctest --test-dir /app/build \
    --output-on-failure -L '^unit$'

echo
echo "Preparing isolated PostgreSQL test database..."

docker network create --driver bridge "$test_network"

network_created=true

docker volume create "$test_volume"

volume_created=true

docker create \
    --name "$test_container" \
    --network "$test_network" \
    --mount "type=volume,source=$test_volume,target=/var/lib/postgresql" \
    -e POSTGRES_DB=sis_test_db \
    -e POSTGRES_USER=sis_test_user \
    -e POSTGRES_PASSWORD=temporary_test_password \
    postgres:latest

container_created=true

docker start "$test_container"

for ((attempt=1; attempt<=60; attempt++)); do
    if docker exec "$test_container" pg_isready \
        -h 127.0.0.1 \
        -U sis_test_user \
        -d sis_test_db >/dev/null 2>&1; then
        break
    fi

    if (( attempt == 60 )); then
        echo "Test database is not ready." >&2
        exit 1
    fi

    sleep 1
done

echo
echo "=== INTEGRATION TESTS ==="

docker run --rm \
    --network "$test_network" \
    -e "DB_HOST=$test_container" \
    -e DB_PORT=5432 \
    -e POSTGRES_DB=sis_test_db \
    -e POSTGRES_USER=sis_test_user \
    -e POSTGRES_PASSWORD=temporary_test_password \
    -e SIS_TEST_MODE=1 \
    "$test_image" \
    ctest --test-dir /app/build \
    --output-on-failure -L '^integration$'

echo
echo "All unit and integration tests passed."
