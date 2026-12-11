#!/usr/bin/bash

set -u # exit on undefined parameters
M=$1
#echo $M
MB=$(basename $M)
#echo $MB
FROM=$2
#echo $FROM
TO=$3
#echo $TO

set -x #show what we do

ffmpeg -v error -an -y -i $M -filter:v 'select=between(n\,'${FROM}'\,'${TO}')'  -frames:v:0 $(( $TO - $FROM + 1 )) Sub${FROM}-${TO}${MB}



