#!/usr/bin/bash -x

ffprobe -v error -show_streams -of json $1

