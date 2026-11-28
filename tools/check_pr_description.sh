#!/usr/bin/env bash

set -euo pipefail

event_path="$GITHUB_EVENT_PATH"
description=$(jq -j '.pull_request.body // ""' "$event_path")
if [[ -z $description ]]; then
  printf '%s\n' 'PR description must not be empty.' >&2
  exit 1
fi

has_matching_line() {
  grep -Eq -- "$1" <<< "$description"
}

require_field() {
  local field=$1
  local pattern="^${field}:[[:blank:]]+[^[:space:]]"
  if ! has_matching_line "$pattern"; then
    printf 'PR description must include a line formatted as "%s: <non-empty text>".\n' "$field" >&2
    exit 1
  fi
}

for field in AI-Usage Testing; do
  require_field "$field"
done
