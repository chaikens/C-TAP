#!/usr/bin/bash 

OF="${1%.*}".frames.csv
set -x
ffprobe -v error -show_frames -of csv $1 > $OF 

