#echo SOURCED: c-TAP-DOIT.h.sh

#Phase 1a,b options additions (value is --option optvalue, etc)
#use opt_phase1a_bitmaps
#use OPT_CamSett

cd ${SOFTWARE_DIR}

###################################
#
#PHASE_1a defined by options or user, #compiled alongside us.
phase1b="Phase1bPipeOpt" #compiled from FLIRanalysisPhase1bCamXPipeOpt.cpp, alongside us.
#
#####################

if ! make --quiet -C ${SOFTWARE_DIR}/src/BabyPiper BabyFilter
then
   echo make the C++ progs in ${SOFTWARE_DIR}/src/BabyPiper failed.  Check this out.
   exit 1
fi
   



if ! make --quiet ${PHASE_1a} ${phase1b} semaphores
then
    echo make the C++ progs in C-TAP we need failed.  Check this out.
    exit 1
fi

if ! make --quiet -C ${SOFTWARE_DIR}/FrameExtractProcess
then
    echo make the C++ progs in C-TAP/FrameExtractProcess we need failed.  Check this out.
    exit 1
fi

if ! mkdir -p $RESULTS_DIR
then
    echo "Cant make RESULTS_DIR"
    exit
fi

if ! SLOW_FILESYS_REPORT=$(df $SLOW_MOVIE_DIR 2>&1 )
   then
       echo Bad SLOW MOVIE DIR
       echo $SLOW_FILESYS_REPORT
       exit
fi


COPYMOVIES=

if [ -n $FAST_MOVIE_DIR"" ]
then
    if [ "$(df $SLOW_MOVIE_DIR)" == "$(df .)" ]
    then
	echo "INF: No movie copying, $SLOW_MOVIE_DIR and $(pwd) are on the same filesystem"
	COPYMOVIES=
    else
	if [ ${USE_OLD_PHASE_1a_RESULT_N}x = "x" ]
	then
	    COPYMOVIES=
	else
	    COPYMOVIES=true
	    mkdir -p $FAST_MOVIE_DIR
	fi
    fi
fi

#echo DEBUG: calculating numMovieFiles
mf_list=$(ls $movie_files 2>/dev/null)
if [ $? != 0 ]
then
    echo ERR: Cannot find the movie files matching your pattern:
    echo
    echo $movie_files
    echo
    echo ERR: Giving up on $JOBNAME, exiting, bye bye.
    exit 1
fi

numMovieFiles=$(echo $mf_list | wc -w )
echo "INF: We will process this (these) size reported $numMovieFiles movie file(s)."


# show sizes after dereferencing symbolic links.
ls -hs --dereference-command-line $movie_files
if [ $? != 0 ]
then
   echo ERR: Trying to find the movies you requested.
   echo ERR: Some error when commanding ls these arguments:
   echo $movie_files
   echo
   echo ERR: Somethings weird, this error should have caused us to exit earlier.
   exit 1
fi

o=0
for movie_file in $movie_files
do
    ((++o))
    echo
    echo "STEP: Begin processing $o of $numMovieFiles movie file(s) "
    echo $(date)

    precopy_movie_file=$movie_file
    
    if [ $COPYMOVIES ]
    then
	moviePrefix=`basename ${movie_file%.$ext}`
	echo INFO: "Checking if we already have the copy"
	if diff $movie_file $FAST_MOVIE_DIR/$moviePrefix.$ext
	then
	    : 'They are the same'
	else
	    echo STEP: 'Copying (rsync) one movie from slow to fast filesystem.'
	    rsync -pH --progress $movie_file $FAST_MOVIE_DIR 
	    if [ $? != 0 ]
	    then
		echo ERR: 'Copying (rsync) failed.  exiting.'
	    fi
	fi
	
	movie_file=$FAST_MOVIE_DIR/$moviePrefix.$ext
	FAST_MOVIE_DELETE_ME=$movie_file
    else
	moviePrefix=`basename ${movie_file%.$ext}`
    fi

    if [ "${KILL_OUR_XTERMS_BEFORE_EACH_MOVIE}"X = "yesX" ]
    then
	kill_our_xterms #our shell fn OK to call with no xterms to kill
    fi

    ###########################################################################
    source ${SOFTWARE_DIR}/code-ONEMOVIE.h.sh
    ###########################################################################
    
    if [ -e Please_Stop_${JOBNAME} ]
    then
	rm Please_Stop_${JOBNAME}
	break
    fi
    
    if [ -e Please_Stop ]
    then
	rm Please_Stop
	break
    fi
	
done

#exit_greeting doesn't exit now.
exit_greeting

exit 0


# buy a Mac or install Linux. Just kidding (But get Ubuntu for Windows!)
# remove all instances of -Ofast (or replace w/ -O3). There should be 4
# Change w=30 to higher nums (go into hundreds or even 1000 if need be)
# to avoid 'Killed' messages. Just make sure still divisible by 216,000
# If FFMPEG is slow i.e. speed=2x instead of ~7-8x from Mac
# change "-threads 0" by 1 until max possible of 16 (a multi-core comp)
# Zero is the default-but doesn't seem to optimize properly on Windows
# Most ideally you run this software on a machine which possesses GPUs!
# superuser.com/questions/1600352/hardware-acceleration-ffmpeg-on-windows




