#!/usr/bin/env bash
# Sync note: this checkout is the public binary repo INMO-X/PixSmartEngine.
set -euo pipefail
echo "Public checkout: $(cd "$(dirname "$0")/.." && pwd)"
echo "Commit from the prepared tree. Do not force-push an existing PixSmartEngine tag."
