#!/usr/bin/bash -x

echo These require an upgraded ffmpeg version, not Ubuntu 22.04s
echo We used 9.0, statically linked .tar
echo 'https://github.com/FFmpeg-Builds/FFmpeg-Builds/releases/download/latest/ffmpeg-n9.0-latest-linux64-gpl-9.0.tar.xz'
echo
which ffmpeg
echo
ffmpeg -version
echo

#########################################

echo Original movie streams and frames

IN=DroneShort1 #input basename
ON=DroneShort1 #output basename

ffprobe -v error -select_streams v -show_streams  -of json  $ON.mp4   > $ON.stream
ffprobe -v error -select_streams v -show_frames   -of csv   $ON.mp4   > $ON.frames

#########################################

echo Draw frame numbers and transcode to ffv1 codec

IN=DroneShort1 #input basename
ON=D           #output basename
if ! [[ -r $ON.mp4 ]] ; then
    ffmpeg -hide_banner -an -i $IN.mp4 \
       -filter:v 'drawtext=fontfile=/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf:text=%{n}:x=(w-tw)-140:y=(2*lh)-80:fontcolor=white:box=1:boxcolor=0x00000099:fontsize=60' \
        -y $ON.mp4 &> $ON.log
fi
ffprobe -v error -select_streams v -show_streams  -of json  $ON.mp4   > $ON.stream
ffprobe -v error -select_streams v -show_frames   -of csv   $ON.mp4   > $ON.frames

#########################################

echo Decimate filter 

IN=D
ON=Ddec5

if ! [[ -r $ON.mp4 ]] ; then
    ffmpeg -hide_banner -an -i $IN.mp4 \
       -filter:v 'decimate=cycle=5'    \
        -y $ON.mp4 &> $ON.log
fi
ffprobe -v error -select_streams v -show_streams  -of json  $ON.mp4   > $ON.stream
ffprobe -v error -select_streams v -show_frames   -of csv   $ON.mp4   > $ON.frames

#########################################

echo Decimate filter with -fps_mode vfr

IN=D
ON=Ddec5vfr

if ! [[ -r $ON.mp4 ]] ; then
    ffmpeg -hide_banner -an -i $IN.mp4 \
       -filter:v 'decimate=cycle=5' -fps_mode vfr   \
        -y $ON.mp4 &> $ON.log
fi
ffprobe -v error -select_streams v -show_streams  -of json  $ON.mp4   > $ON.stream
ffprobe -v error -select_streams v -show_frames   -of csv   $ON.mp4   > $ON.frames

#########################################

echo 'setpts=N/TB'

IN=D
ON=Dpts1

if ! [[ -r $ON.mp4 ]] ; then
    ffmpeg -hide_banner -an -i $IN.mp4 \
       -filter:v 'setpts=N/TB'         \
        -y $ON.mp4 &> $ON.log
fi
ffprobe -v error -select_streams v -show_streams  -of json  $ON.mp4   > $ON.stream
ffprobe -v error -select_streams v -show_frames   -of csv   $ON.mp4   > $ON.frames

#########################################

echo 'setpts=N/TB and -fps_mode vfr'

IN=D
ON=Dpts1vfr

if ! [[ -r $ON.mp4 ]] ; then
    ffmpeg -hide_banner -an -i $IN.mp4 \
       -filter:v 'setpts=N/TB' -fps_mode vfr     \
        -y $ON.mp4 &> $ON.log
fi
ffprobe -v error -select_streams v -show_streams  -of json  $ON.mp4   > $ON.stream
ffprobe -v error -select_streams v -show_frames   -of csv   $ON.mp4   > $ON.frames

#########################################

echo 'setpts=N/100/TB'

IN=D
ON=Dpts100

if ! [[ -r $ON.mp4 ]] ; then
    ffmpeg -hide_banner -an -i $IN.mp4 \
       -filter:v 'setpts=N/100/TB'     \
        -y $ON.mp4 &> $ON.log
fi
ffprobe -v error -select_streams v -show_streams  -of json  $ON.mp4   > $ON.stream
ffprobe -v error -select_streams v -show_frames   -of csv   $ON.mp4   > $ON.frames

#########################################

echo 'setpts=N/100/TB -fps_mode vfr'

IN=D
ON=Dpts100vfr

if ! [[ -r $ON.mp4 ]] ; then
    ffmpeg -hide_banner -an -i $IN.mp4 \
       -filter:v 'setpts=N/100/TB' -fps_mode vfr    \
        -y $ON.mp4 &> $ON.log
fi
ffprobe -v error -select_streams v -show_streams  -of json  $ON.mp4   > $ON.stream
ffprobe -v error -select_streams v -show_frames   -of csv   $ON.mp4   > $ON.frames

#########################################
