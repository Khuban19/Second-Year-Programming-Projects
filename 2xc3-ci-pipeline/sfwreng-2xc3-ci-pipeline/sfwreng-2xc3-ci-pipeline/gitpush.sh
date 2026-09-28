#!/bin/bash
filename=$1
commit_mess=$2
git add filename
git commit -m commit_mess
git push origin
