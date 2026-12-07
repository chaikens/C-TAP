#!/usr/bin/bash 

SVG_EDITOR=inkscape
echo Hi.  This opens $SVG_EDITOR on the given movie file.
echo 'Find  CROP_* Camsetts coords of pointer from lower left corner.'
MOVIE_FILE=$1
JPG_FILE="${MOVIE_FILE%.*}".jpg
set -x
ffmpeg -hide_banner -an -y -v error -i $MOVIE_FILE -frames:v 1 $JPG_FILE
inkscape $JPG_FILE
rm $JPG_FILE
