#!/usr/bin/bash -x

#Must us an up-to-date version of ffmpeg for the drawtext args
ffmpeg=/media/seth/TerabyteSandisk/ffmpegfast/bin/ffmpeg

DRAW_FRAME_NUM_FILTER='drawtext=font=ariel.ttf:text=%{n}:x=(w-tw)-140:y=main_h:y_align=baseline:fontcolor=white:box=1:boxcolor=0x00000099:fontsize=60'

DEST=$1
shift

if [[ ! -d $DEST ]]
then
    echo First arg, destination, $DEST must be a directory
    exit 1
fi

for m in $@
do
    mbase=$(basename $m)
    $ffmpeg -y -v error -an -i $m -filter:v $DRAW_FRAME_NUM_FILTER $DEST/$mbase
done
