#!/bin/bash
git add "$1" ## arg 1: filename to add to git
git commit -m "$2" ## arg 2: commit message
git tag "$3" ## arg 3: tag like v1.0.0
git push origin
git push origin "$3" ## pushes tag along with the files
