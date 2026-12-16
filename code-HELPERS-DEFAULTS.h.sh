#echo SOURCED: code-HELPERS-DEFAULTS.h.sh
set -u #NOW, expanding undefined shell variables will give an error like in decent languages!

#help diagnose ffmpeg? changing termios
# Some ffmpeg calls sometimes leave messed up terminal settings.
# Set this to get stty to print all settings to help diagnose that.
# Meanwhile, we call tset after ffmpeg calls!
# If you set this in C-TAP-<jobname>.sh, you might also command
# stty -g; tset; stty -g
#before . code-HELPERS-DEFAULTS.h.sh
STTY_G= #"stty -g"

$STTY_G
tset
$STTY_G

#Let's try to avoid leaving the terminal messed up if user interrupts the job.
#TODO: explore other failures and what to trap to restore sane terminal settings.

trap 'echo Received INT ^C signal, will tset before exit. FYI we do stty -g first; stty -g; tset; exit' INT

source code-HELPERS.h.sh
start_dir=$(pwd)

JOBNAME=$(basename $0 | sed -n 's/C-TAP-\(..*\).sh/\1/p')
if [ $JOBNAME"" = "" ]
then
    echo 'Your top level script should be named C-TAP-<jobname>.sh'
    echo not $0
    echo Sorry you can recode all this though since it is open/free.
    exit 1
fi

#DOC: width height
#We try to set these when needed automatically now.
#After testing, please remove any settings in C-TAP-job.sh scripts.
#When Phase1a is run, the input movie file is probed by ffmpeg to set these
#However, when USE_OLD_PHASE_1a_RESULT_N=nnn is set so movie.out.nnn
#is reused, the movie is not probed (since we don't need it and may have
#removed or reused its storage).  Then, width and height should be set
#manually.


#
# defaults
#

#DOC: If you want varible frame rate filtering, please use
# $SET_VFR_OPTION in ffmpeg extract commands because the correct ffmpeg
# option varies with ffmpeg's verision!

#DOC: SET_VFR_OPTION
#Give ffmpeg option $SET_VFR_OPTION after extraction filter if variable frame rate is wanted.
#
#
# We found that in ffmpeg versions 8 and 9, -fps_mode vfr must be used, and in
# the Ubuntu 22's ffmpeg, version 4, it must be -vsync vfr
#

if ffmpeg -hide_banner -help long | grep fps_mode > /dev/null  #don't bother users
then
    SET_VFR_OPTION=' -fps_mode vfr'
else
    if ffmpeg -hide_banner -help long | grep vsync > /dev/null 
    then
	SET_VFR_OPTION=' -vsync vfr'
    else
	echo WARNING: failed to determine via ffmpeg -help long whether your version should
	echo WARNING: use -fps_mode vfr or -vsync vfr to enable variable frame rate output
	echo WARNING: from the first filtering of your movie.
	echo WARNING: We did SET_VFR_OPTION=\"\"
    fi
fi

#DOC: FFMPEG_SS_TO_OPTIONS
# user sets with say -ss 00:45 -to 01:45 to select portion to use.
FFMPEG_SS_TO_OPTIONS=

#DOC: FRAME_NUM_FONT
#
# With ffmpeg version 9, prebuilt installation, font selection by simple
# family name fails.  So we found it necessary to specify the full pathname.
# You may have to overide this in your system.
#
#Leave for C-TAP-<jobname>.sh for now.
#FRAME_NUM_FONT_FILE="/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf"
#
# It may be necessary to replace
#                        font=ariel.ttf
# with                   fontfile=$FRAME_NUM_FONT_FILE
# if you ffmpeg was not built with --enable-libfontconfig --enable-libfreetype
#

#DOC: DRAW_FRAME_NUM_FILTER
#  use $DRAW_FRAME_NUM_FILTER for the first filter in your C-TAP-<jobname>.sh
#  setting of FFMPEG_EXTRACT_FILTER
#
#  pixel lengths below would vary with the resolution of the input movies
#  see ffmpeg-filters drawtext documentation

#For now at least leave this default 
#DRAW_FRAME_NUM_FILTER="drawtext=fontfile=$FRAME_NUM_FONT:text=%{n}:x=(w-tw)-140:y=(2*lh)-130:fontcolor=white:box=1:boxcolor=0x00000099:fontsize=60"

#DRAW_FRAME_NUM_FILTER="drawtext=font=ariel.ttf:text=%{n}:x=(w-tw)-140:fontcolor=white:box=1:boxcolor=0x00000099:fontsize=60"

#DOC: MOVIE_, PIXPROC_, USER_
# You will likely need to override these depending on original resolution,
# resolution down-scaling, and specifying crop parameters and exclusion zones.
#Specify relative scaling between:
MOVIE_SCALE=1    #the original or preprocessed movie
PIXPROC_SCALE=1  #CTAP processing and baby movie
USER_SCALE=1     #Position, size, crops in CamSett and exclusion zones

#DOC: NEW_BABY_DEVEL
# for now, new means the baby movie frames are selected by a filter
# on the output of a 2nd run of ffmpeg that writes yuv frames to a pipe.
# When set to no, bitmaps must have been extracted and they are used
# to make the baby movie
#NEW_BABY_DEVEL=yes

#For current releases, the 1a pipeline arch will be mandatory, so
#babymovie making will be mandatory also.  Hence we don't use this
#variable for decision making
ARCHITECTURE=pipeline

#I thought that when running parallel jobs on an overloaded system, thrashing
#would reduce performance.  But I noted little or no difference.
ALLOW_THRASHING_BABIES="yes"       # yes will disable semaphore mutexing of baby making.
#IDEA!! Use >1 initialize semaphore to limit HOW MANY baby makers compete!

#DOC: Run xterm window to view logs or files with less -f or tail -f
#if no, print what filename to monitor.
POPUP_PROGRESS_XTERMS=yes

xterm_ffmpeg_pid=  #not for config.  empty, store single pid so we can test and eventually kill

#DOC: KILLALL_XTERMS_AT_START control whether to run killall xterm near the beginning
KILLALL_XTERMS_AT_START="yes" #default is do killall xterm near beginning
#so xterms still running after a previous job had failedwill be killed.
#Yes may be user preference.
#No might be helpful if xterms are used for other things too.
#no is a good choice when running concurrent jobs!

#DOC: KILL_OUR_XTERMS_BEFORE_EACH_MOVIE
KILL_OUR_XTERMS_BEFORE_EACH_MOVIE="yes"
#"OUR" means xterms our job run created, their pids stored in our xterm_.._pid variables.
#no is a good choice when analyzing single movies

#DOC: KILL_XTERMS_DONT_ASK
KILL_XTERMS_DONT_ASK="no"
#default: Ask user at shell to kill our xterms, give 20 sec to answer yes.

#DOC: XTERM_PARAM=
XTERM_PARAM=" -fn 7x13bold "

XTERM_LOG_OPTS=" -geometry 60x8-0+50 "
XTERM_FFMPEG_OPTS="-bg "'#E0FFFF'"  -geometry 60x8-200+100 "
XTERM_P1a_OPTS="-bg "'#E0E0FF'"  -geometry 60x8-400+150 "
XTERM_P1b_OPTS="-bg "'#FFFFE0'"  -geometry 60x8-600+200 "



#DOC: RUN_EXPLANATION will be printed in the .log file
RUN_EXPLANATION=""

#DOC: DEBUG currently not used
DEBUG=false

#DOC: SOFTWARE_DIR where C-TAP .sh scripts and unix executables live.
SOFTWARE_DIR=$(pwd)


#DOC: OPT_BIG_FAST_DIR directory for subdirs we make for
#bitmaps (eventually perhaps others).  The filesys should be large.
#After possibly overridden in C-TAP-job.sh,  it's only used to help define
# BITMAPS_PARENT_DIR
# BITMAPS_DIR_NAME
# BITMAPS_DIR
OPT_BIG_FAST_DIR=$(pwd)

#DOC: RESULTS_DIR where result files for job will be stored.
RESULTS_DIR="${SOFTWARE_DIR}/RESULTS-${JOBNAME}"

#DOC: USE_OLD_PHASE_1a_RESULT_N control whether or not to run Phase1a
#What to do
#Keep "" to do it in this run.
#Set to an old run number to skip and use the result of run N
# for the next phase
USE_OLD_PHASE_1a_RESULT_N=

#DOD: PHASE_1a executable name in SOFTWARE_DIR.
PHASE_1a="F1a.orig"

#DOC: PHASE_1b_VERBOSE gives the Phase1b option
# " --verbose-file $phase1b_verbose_base "
# phase1b_verbose_base is local to code_ONEMOVIE.h.sh
#The resulting files are input to the Python plotting
#visualization of how frames are selected for the baby movie.

PHASE_1b_VERBOSE=yes

#DOC: MAKE_BABY_MOVIE name tells all
MAKE_BABY_MOVIE=yes


#DOC: EXT baby movie extension
EXT="MOV" #baby movie extension

#In the framefile baby movie making architecture, the
# .bmps extracted from the movie are named thumbNNNNNN.bmp
# The baby movie making process then takes the ones selected
# in the .out file and draws circles (and maybe more info)
# into them.  The .bmps with circles are named picNNNNNN.bmp.

#note: the picNNNNNN.bmps are always cleared before starting a new movie
#because they will be different even when the thumbNNNNNN.bmps have
#been reused.

#DOC: KEEP_THUMB_BMPS See code-BABYMOVIE-ALL-INCL-BITMAP.h.sh
KEEP_THUMB_BMPS=no
#Do not delete the thumbNNN.bmp files after making the baby movie.
#Set to yes for when you need to reuse the extracted bitmaps

#DOC: KEEP_PIC_BMPS for frame file baby movie making,
#do not delete an extracted bitmap after making the image with circle from it.
#Set to yes for when you need to reuse the extracted bitmaps
KEEP_PIC_BMPS=no

#DOC: RENAME_THUMB_TO_PIC_TO_DRAW_CIRCLE 
RENAME_THUMB_TO_PIC_TO_DRAW_CIRCLE="no"  # see code-BABYMOVIE-ALL-INCL-BITMAP.h.sh
# If this is yes, AND KEEP_THUMB_BMPS=yes,
# instead of commanding imagemagick to create an new .bmp in which it drew our
# circle (maybe in the future, other info), please rename thumbN.bmp to picN.bmp
# and use picN.bmp for imagemagick's input and output
# This variation was for performance improving development.
# Pipelined baby making does not use use this to draw the circle.

#DOC: When using the pipeline, for visualization and analysis, we may save as files
# the .bmp images our pipeline converted from the stream of yuvs extracted by ffmpeg.
# Set this to yes if so.  Yuvs for making the baby movie will still be extracted again.
# Use framefile architecture if you want to use them for the baby movie.
PIPE_CAPTURE_BMPS=no


#DOC: PHASE1A_OTHER_OPTIONS
#Other and future uses will not use this, it's referred in the Phase1a command.
CAMERA_INDEX_OPTION="--camera-index 0"

#
# for ARCHITECTURE=framefile only
#
#DOC: REUSE_BMPS
REUSE_BMPS=no

#DOC: BITMAPS_PARENT_DIR
#for BABY MOVIE always, and also pipeline
BITMAPS_PARENT_DIR=$(pwd)

#DOC: BITMAPS_DIR_NAME
#for BABY MOVIE always, and also pipeline
BITMAPS_DIR_NAME="bitmaps"

#DOC: SLOW_MOVIE_DIR Directory for the input movies.
# Our default is that they should be preprocessed.
SLOW_MOVIE_DIR=$(pwd)

#DOC: FAST_MOVIE_DIR
#Set this so that when the next movie is to be done,
#it is copied to a faster dir, used from there, and
#the copy is deleted when done.
FAST_MOVIE_DIR=$(pwd)/TMPMOVIEDIR

#In no case do we delete the original copy.

#DOC: PIPE_DIR where named pipe (files) are created, if any.
#for ARCHITECTURE=pipeline only
PIPE_DIR=${SOFTWARE_DIR}

#DOC: MAKE_BABY_MOVIE 
#Good only for framefile for now; for pipeline
#is set to "no" in code-SYSCONFIG.h.sh
MAKE_BABY_MOVIE="yes"

#DOC: PHASE_1b_LEVEL
#1b Analysis parameter (NOT in CamSett!)
PHASE_1b_LEVEL=0.5

#DOC: PHASE_1b_LEVEL_REDO
#1b Analysis parameter (NOT in CamSett!)
PHASE_1b_LEVEL=0.5
PHASE_1b_LEVEL_REDO=0.98

#DOC: CAMSETT_OPT
#set in C-TAP-job.sh script to "" or "--CamSett-file <path to a CamSett file>"
#If CAMSETT_OPT="" the C++ programs will read the (default) $SOFTWARE_DIR/CamSett.txt
#
# We conveniently embed CamSett file contents into the C-TAP-job.sh script
# with a "here" document redirecting a cat command to a file (tempCamSett.txt)
# and setting CAMSETT_OPT="--CamSett-file $(pwd)/tempCamSett.txt" 
CAMSETT_OPT=


#
# defaults for development releases only
NEW_BABY_DEVEL=yes

#
#  shell functions specific to us
#

#DOC: xterm_pids internal, lists pids of xterms we kill at the end of a movie run.
xterm_pids=
function kill_our_xterms() {
    #do it by PID
    if [ "${xterm_pids}"none != "none" ]
    then
	kill ${xterm_pids[*]}
	xterm_pids=
    fi
    if [ ${xterm_ffmpeg_pid}x != "x" ]
    then
	kill ${xterm_ffmpeg_pid}
	xterm_ffmpeg_pid=
    fi
}


function exit_greeting() {
echo
echo "True, full consciousness can now be reasserted by you poor human user."

#the exiting skit is clumsy on slow ssh connections, so we don't do it for now

cd ${start_dir}
if [[ $POPUP_PROGRESS_XTERMS = yes ]]
then
    echo
    echo "See the results in the xterms."
    if [[ ${KILL_XTERMS_DONT_ASK} = yes ]]
    then
	$(kill_our_xterms) 
    else
	if ! read -p "Type yes to kill the xterms. Or, no, or wait 20sec:" -t 20 readin
	then
	    echo OK. Time for asking done, leaving the xterms.
	    echo Kill them manually or use ./killxterms.sh
	else
	    if [[ $readin = yes ]]
	    then
		$(kill_our_xterms)
	    else
		echo Kill them manually or use ./killxterms.sh
	    fi
	fi
    fi
fi

if [ $MAKE_BABY_MOVIE"wawa" = "yeswawa" ]
then
    if [ ${phase1b_failed}"wawa" = "nowawa" ]
    then
	echo "cd ${RESULTS_DIR} ; pwd; ffplay -hide_banner -f mov ${baby_movie_logn}" > m
	#echo I created file m which contains
	#cat m
	echo
	echo 'ffplay keys: --DownArrow-- to back up, --s-- to step frame, --space-- to play/pause' 
	echo 'To see the Baby Movie, type source m (or . <space> m), it puts you in RESULTS dir. too'
	echo
    else
	echo
	echo "cd ${RESULTS_DIR}; pwd " > m
	echo 'Phase1b failed (no events), no baby movie, sorry.'
	echo 'To cwd to RESULTS dir, type source m (or . <space> m)'
	echo
    fi
else
        echo
	echo No baby movie requested.
	echo "cd ${RESULTS_DIR}; pwd " > m
	echo To cwd to RESULTS dir ${RESULTS_DIR}, type source m '(or . <space> m)'
	echo
fi

#
# THIS IS WEIRD--it's caused by ffmpeg displaying progress or querying the user for yes or help.
# Somehow, we end up with -echo (no echo) in terminal settings at this point.
#
#fixed by a kluge..we run tset in various places.
}
