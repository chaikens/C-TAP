#!/usr/bin/bash -x

ffmpeg -hide_banner -v error -an -i $1 -codec:v copy soundless.$1



