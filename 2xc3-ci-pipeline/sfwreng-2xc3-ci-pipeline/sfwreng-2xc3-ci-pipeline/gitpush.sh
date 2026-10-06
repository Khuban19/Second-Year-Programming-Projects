#!/bin/bash
git add "$1"
git commit -m "$2"
git tag "$3"
git push origin
git push origin "$3"
