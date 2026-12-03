#echo SOURCED: code-SYSCONFIG.h.sh

if [[ ${POPUP_PROGRESS_XTERMS} = yes ]]
then
   if ! which xterm &>/dev/null
   then
       POPUP_PROGRESS_XTERMS=no
       echo WARN: You dont have the xterm program so POPUP_PROGRESS_XTERMS is set to no.
   fi
fi

OPT_BIG_FAST_DIR=${FAST_FILESYS_DIR_IF_USED:-${OPT_BIG_FAST_DIR}}

BITMAPS_PARENT_DIR=$OPT_BIG_FAST_DIR/bmdir
BITMAPS_DIR_NAME="bitmaps-${JOBNAME}"
BITMAPS_DIR="${BITMAPS_PARENT_DIR}/${BITMAPS_DIR_NAME}"

if [ $ARCHITECTURE = "pipeline" ]
then
    #echo DEBUG: code-SYSCONFIG pipeline branch
    unset REUSE_BMPS
    #for current releases, we always pipeline the babymovie making.
    #if [ ${NEW_BABY_DEVEL} = "no" ]
    #then
	#echo DEBUG: making bitmaps dir in NEW_BABY_DEVEL = no branch.
	#if ! mkdir -p $BITMAPS_DIR
	#then
	#    echo Cant make BITMAPS_DIR $BITMAPS_DIR
	#    exit 1
	#fi
    #else
	unset BITMAPS_DIR
    #fi
fi

if [ $ARCHITECTURE = "framefile" ]
then
    unset PIPE_DIR  #Maybe we'll use pipes for something else in the future.
    #echo DEBUG: making bitmaps dir in framefile branch.
    if ! mkdir -p $BITMAPS_DIR
    then
	echo Cant make BITMAPS_DIR $BITMAPS_DIR
	exit 1
    fi
fi

if [ ${KILLALL_XTERMS_AT_START}"xx" = "yesxx" ]
then
    killall -q xterm
fi
