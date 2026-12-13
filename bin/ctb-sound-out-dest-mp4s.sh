#!/usr/bin/bash -x

DEST=$1
shift

if [[ ! -d $DEST ]]
then
    echo First arg, destination, $DEST must be a directory
    exit 1
fi

for m in $@
do
    audio_remove.sh $m
    mv soundless.$m $DEST/$m
done
