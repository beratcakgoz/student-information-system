#!/bin/bash

set -euo pipefail

echo "Starting Student Information System..."

if ! command -v docker >/dev/null 2>&1; then
    echo "Docker is not installed." >&2
    exit 1
fi

echo "Docker setup will be completed in Week 2."
