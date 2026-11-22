#!/usr/bin/bash
#####################################################################
# To eventually support modified redos commanded in the RESULTS dir,#
# please code your full pathname to the C-TAP dir here.             #
# DO NOT encode $(pwd) instead because this script will             #
# be copied to the RESULTS dir.                                     #
# This feature is not working yet                                   #
#####################################################################
LITERAL_CTAP_SW_PATHNAME=/data/GIT/C-TAP
##############################
cd $LITERAL_CTAP_SW_PATHNAME #
#########################################
#FOR STANDARD USAGE, EDIT ONLY          #
#THE FILE-NAME OF THIS SCRIPT           #
#AND CODE OUTSIDE BOXES LIKE THIS.      #
#THE FILE-NAME SHOULD HAVE THE FORM     #
#  C-TAP-<jobname>.sh                   #
source code-HELPERS-DEFAULTS.h.sh       #
echo Results will be in $RESULTS_DIR    #
echo STEP: Do and check settings.       #
# You can modify RESULTS_DIR            #
#########################################

#When you had a good run numbered N, you could just
#redo Phase1b and babymovie making by setting this:
#
#USE_OLD_PHASE_1a_RESULT_N=1

#You could use this feature to experiment with the CamSett
#parameters, conveniently set in this script below, that
#do not change Phase1a results.

#When input movies are in a slow filesystem, you can specify
#where in big fast filesystem we will copy them for temporary use.
#(If the filesystems are the same, we don't copy.)
#
OPT_BIG_FAST_DIR="/media/seth/CTAP"

#we may need this to store lots of big bitmaps
FAST_FILESYS_DIR_IF_USED="/media/seth/CTAP"

PHASE_1a=F1a.orig #keep for devel

ARCHITECTURE="pipeline"  #keep for devel

if [ $ARCHITECTURE = "pipeline" ] #keep for devel
then
    PIPE_CAPTURE_BMPS=no
    if [ ${PIPE_CAPTURE_BMPS}xx = yesxx ]
    then
	BITMAPS_DIR_NAME="bitmaps-${JOBNAME}" 
	BITMAPS_PARENT_DIR=$FAST_FILESYS_DIR_IF_USED/bmdir 
	BITMAPS_DIR="${BITMAPS_PARENT_DIR}/${BITMAPS_DIR_NAME}"
    fi
else
    echo This top level script is for pipeline architcture, but ARCHITECTURE was not set for that.
fi

###########END OF users' system configuration settings###
source code-SYSCONFIG.h.sh                              #
#########################################################

###################################################
# Please configure here which movie(s) to process #
# SLOW_MOVIE_DIR default is cwd of this script,   #
# but it is convenient to change it since movies  #
# are typically on secondary or removable drives. #
###################################################
#SLOW_MOVIE_DIR=$(pwd)

ext=mp4  #TO DO--refactor to a CAP_UND style USER_SETTING, not internal-var.
movie_files="$SLOW_MOVIE_DIR/DroneShort1HalfDecimated.$ext"
#### note-we use different names for the same movie
#    to separate results of different experiments.

###################################################################
#Here is how to configure a dir full of movies for research, not  #
# testing: movie_files="$SLOW_MOVIE_DIR/N884A6_ch1_main_*.$ext"   #
###################################################################

#################################
source code-MOVIES.h.sh         #
#################################

#Now for settings relevent for movies with common origin and details.
#All the settings are copied into the job run's log file.

#Don't use default CamSett.txt file
#OPT_CamSett="--CamSett-file $(pwd)/CamSett.txt"

# We found that when going from half to full resolution,
# multiplying biggestPix (67) by 4 restored comparative results.
# It's the maximum number of pixel extreme diffs for which
# one Phase1b condition is necessary.  300 used below doesn't hurt.
#
# CROP_XF= 858 because this is just below the bottom of our exclusion zone.
#
#Warning: For now, the ORDER of settings below must be respected.
#(The current code pays no attention to the names!)
cat > tempCamSett.txt <<EOF
smallestThr= 0
biggestThr= 256
smallestPix= 0
biggestPix= 67
SkewGaussAmpl= 0.633
SkewGaussXi= 1.97
SkewGaussOmega= 1.89
SkewGaussAlpha= 2.5
NumPixAbvThrSumMin= 0
NumPixAbvThrSumMax= 3
SubThr= 20
RewFram= 0
ForFram= -2
FramBefNew= 1
FracYes= 1.0
CROP_XI= 0
CROP_XF= 858
CROP_YI= 0
CROP_YF= 1919
mainThreshold= 1
EOF

PHASE_1b_LEVEL=0.5
PHASE_1b_LEVEL_REDO=0.98

OPT_CamSett="--CamSett-file $(pwd)/tempCamSett.txt"

#The FLIR Algorithm sometimes requires the frame sequence to be decimated.
#So, frame times get lost when extracted!

# Information about FFMPEG_EXTRACT_FILTER
# Basically, we usually preprocess the input movies, using the scripts in the PP dir
# which are (currently) independent of this script.  When prepropressing is done,
# the filter set below should be empty.  This script uses ffmpeg only to extract frames.
#
#FFMPEG_EXTRACT_FILTER=""
#
# When you do not use preprocessing, the above filter string should do frame number drawing
# followed by any processing which would be part of the FLIR algorithm.  
#
# AND, this script should input the PREPROCESSED movies.
# 
# Explanation
# (1) We usually want the original frame numbers to be drawn into each frame.  That
#     will be done by the first filter of the ffmpeg run on the original movie.
# (2) Often but not always we want the first ffmpeg run to decimate, change encoding,
#     or reduce resolution. The FLIR Algorithm sometimes requires the frame sequence
#     to be decimated, when the objects move slowly. So, frame times get lost.
# (3) The first ffmpeg run result movis is used twice: First it provides the input
#     frames to Phase1a, and second the frames selected by Phase1b to make the baby movie.
# (4) Convenience and practicality on very short test/demonstration movies lead us to
#     skip preprocessing.  So then, we encode the frame numbering and decimation, etc.,
#     in the filter we use:
#
# The numbers 140, 80, 60 are good for 3840x2160 input movies, which is all we used so far.
# (The scaling for half-resolution is done afterward.)
#
#For HALF FRAME with DECIMATION extraction by ffmpeg
#Also, the 2nd filter setpts is set presentation timestamps
#FFMPEG_EXTRACT_FILTER='-report -filter:v drawtext=fontfile=/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf:text=%{n}:x=(w-tw)-140:y=(2*lh)-80:fontcolor=white:box=1:boxcolor=0x00000099:fontsize=60,scale=trunc(iw/4)*2:trunc(ih/4)*2,decimate=cycle=5,setpts=N/100/TB -fps_mode vfr'

#
# We found that in ffmpeg versions 8 and 9, -fps_mode vfr must be used, and in
# the Ubuntu 22's ffmpeg, version 4, it must be -vsync vfr
#

#
# With ffmpeg version 9, prebuilt installation, font selection by simple
# family name fails.  So we found it necessary to specify the full pathname.
#
FFMPEG_EXTRACT_FILTER=' -filter:v drawtext=fontfile=/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf:text=%{n}:x=(w-tw)-140:y=(2*lh)-130:fontcolor=white:box=1:boxcolor=0x00000099:fontsize=60,scale=trunc(iw/4)*2:trunc(ih/4)*2,decimate=cycle=5,setpts=N/100/TB'$SET_VFR_OPTION
# Full (Resolution) setting above differs from Half only in that full omits the filter
# scale=trunc(iw/4)*2:trunc(ih/4)*2

#Beware: ffmpeg option names are -single_dash_underscore_sep.
#Whilst our C++ commands use Unix style --double-dash-dash-sep.

# Eventually we may want to use -filter_complex
# setpts is set presentation timestamps

#for HALF-RESOLUTION with DECIMATION extraction.
#FFMPEG_EXTRACT_FILTER="-vf scale=trunc(iw/4)*2:trunc(ih/4)*2,decimate,setpts=N/100/TB" 

#See code-ANALYSIS.h.sh for the ffmpeg commands using this (or these) above
# single output options.

#For FULL FRAME with DECIMATION extraction by ffmpeg
#Also, the 2nd filter setpts is set presentation timestamps

#for HALF-RESOLUTION, ditto (simply add the scale filter)
#FFMPEG_EXTRACT_FILTER="-vf scale=trunc(iw/4)*2:trunc(ih/4)*2,decimate,setpts=N/100/TB" 

# THIS DroneShort1.mov ONLY: In the Phase1a C++ program, we wrote an exclusion
# zone function for DroneShort1, and also named a camera for it.
#for the DroneShort1.mov only, both pipeline and framebmp arch,
#(1) --camera-index 1 selects the exclusion zone to hide the data/time display.
#    We hard coded this and camera name DroneShort1.
#    --camera-indes 2 selects the exclusion zone to hide the data/time display and
#    a region containing the tree line.
#(2) CROP just below the bottom of the non-excluded region, for efficiency sake.


# These are used for both pipeline and frame .bmp architectures.

#for FULL FRAME resolution, DECIMATED/pts extraction: 

#Todo automate away this:
MOVIE_TO_FRAME_DIV=2 #for Half resolution

#These should vary with resolution
MOVIE_SCALE=2   #the original or preprocessed movie		      
PIXPROC_SCALE=1 #FLIR processing and baby movie		      
USER_SCALE=1    #Position, size, crops in CamSett and exclusion zones

OTHER_OPTIONS=" --camera-index 2"

#on the other hand, For FULL FRAME, (DECIMATED) RESOLUTION
#     MOVIE_TO_FRAME_DIV=1  #used by pipe arch, but not yet here.
#     MOVIE_SCALE=2
#     PIXPROC_SCALE=1
#     USER_SCALE=1
#     OTHER_OPTIONS="--no-crop --camera-index 2"

#In the Phase1a C++ program, we wrote
#an exclusion zone function for DroneShort1,
#and also named a camera for it.

##### Explain your run into the log at top and for each movie###

RUN_EXPLANATION="Explanation: ffmpeg .mp4---->Half len/wid decimated frame (ffmpeg filter) .yuv raw (our table based YUVtoBMP pipeline)----->.bmp sequence -----> (Phase1aPipe) (redirects to/from files) > movie.int > (Phase1bPipe) > file.out  This is coded by $0"

echo $RUN_EXPLANATION

####################################
source code-ANALYSIS.h.sh          #
source code-DOIT.h.sh              #
####################################
