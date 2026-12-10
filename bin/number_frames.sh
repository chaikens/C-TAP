#!/usr/bin/bash


DRAW_FRAME_NUM_FILTER='drawtext=font=ariel.ttf:text=%{n}:x=(w-tw)-140:fontcolor=white:box=1:boxcolor=0x00000099:fontsize=60'

set -x

ffmpeg -v error -i $1 -filter:v $DRAW_FRAME_NUM_FILTER numbered.$1

