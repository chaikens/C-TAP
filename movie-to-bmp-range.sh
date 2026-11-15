#!/usr/bin/bash
##
## movie-to-bmp-range.sh moviefile dir-for-bmps start end
##    extracts frames numbered from start to end inclusively,
##    and stores them as .bmp inages in dir-for-bmps
##    under the names frame000001.bmp, ..., frameEEEEEE.bmp
##    where EEEEEEE is the number of frames, end-start+1
##    Thus, frameNNNNNN.bmp contains frame numbered start-1+NNNNNN
##    (Don't know of an ffmpeg option start file name numbers otherwise.)
##
##   Only tests existence of arguments, other errors left to ffmpeg
##

MOVIE=$1
WHERE=$2
START=$3
END=$4

numre='^[0-9]+$'

if ! [ -r $1 ] ; then
    echo "error: Arg 1 must be a movie file"
    exit 1
fi

if ! [ -d $2 ] ; then
    echo "error: Arg 2 must be a dir."
    exit 1
fi

if ! [[ $3 =~ $numre ]] ; then
    echo 'error: Arg 3 must be an int >= 0.'
    exit 1
fi

if ! [[ $4 =~ $numre ]] ; then
    echo 'error: Arg 3 must be an int >= 0'
    exit 1
else
    if (( $4 < $3 )) ; then
	echo 'error: Start frame  must be <= end number'
	exit 1
    fi
fi

ffmpeg -v error \
       -i $1  \
      -filter:v "select=between(n\,$3\,$4)" \
      -frames:v:0 $(( $4 - $3 + 1 )) $2/frame%06d.bmp
