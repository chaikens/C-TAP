#!/usr/bin/bash

#Must us an up-to-date version of ffmpeg
ffmpeg=/media/seth/TerabyteSandisk/ffmpegfast/bin/ffmpeg

#DRAW_FRAME_NUM_FILTER='drawtext=font=ariel.ttf:text=%{n}:x=(w-tw)-140:fontcolor=white:box=1:boxcolor=0x00000099:fontsize=60'

DRAW_FRAME_NUM_FILTER='drawtext=font=ariel.ttf:text=%{n}:x=(w-tw)-140:y=main_h:y_align=baseline:fontcolor=white:box=1:boxcolor=0x00000099:fontsize=60'

set -x

$ffmpeg -y -v error -an -i $1 -filter:v $DRAW_FRAME_NUM_FILTER numbered.$1

