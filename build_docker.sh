#!/bin/bash
NAMESPACE="${1:-codebase_b783_app}"
docker build -t "$NAMESPACE" .