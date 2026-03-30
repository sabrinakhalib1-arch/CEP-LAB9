#!/bin/bash
if [ -z "$GITHUB_TOKEN" ]; then
    echo "Error: GITHUB_TOKEN secret not found."
    exit 1
fi

git push https://${GITHUB_TOKEN}@github.com/sabrinakhalib1-arch/CEP-LAB9.git main
