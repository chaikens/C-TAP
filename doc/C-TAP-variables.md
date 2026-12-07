set/modified in C-TAP-job.sh

source code-HELPERS-DEFAULTS.h.sh 


NEW_BABY_DEVEL=yes

TRY_CONVERT_picbmp_TO_picbmp=yes
ALLOW_THRASHING_BABIES=yes

KEEP_BABY_BMPS=no
KILL_OUR_XTERMS_ONE_DONE=yes

FAST_MOVIE_DIR=/dev/shm/TMPMOVIES
FAST_FILESYS_DIR_IF_USED=/data/CTAP/scratch

BITMAPS_PARENT_DIR=$FAST_FILESYS_DIR_IF_USED/bmdir 
BITMAPS_DIR_NAME="bitmaps-${JOBNAME}"
BITMAPS_DIR="${BITMAPS_PARENT_DIR}/${BITMAPS_DIR_NAME}"

PHASE_1a=F1a.orig
PHASE_1a_RESULT_OLD_N_OR_NONE=

ARCHITECTURE="pipeline"

source code-SYSCONFIG.h.sh

ext=mp4  #TO DO--refactor to a CAP_UND style USER_SETTING, not internal-var.

SLOW_MOVIE_DIR=/media/seth/SilverOrig/PP-2025-04-28
#movie_files=$(echo ${SLOW_MOVIE_DIR}/N*main_2025mmdd{04,17,18,19,20,21,22,23}*.mp4)
#------------------------------------------------0428------------------------------
#  HERE YYYYMMDD must be 8 adjacent digits--no hyphens unlike our dir names.
movie_files=$(echo ${SLOW_MOVIE_DIR}/N*.mp4)

source code-MOVIES.h.sh         #

cat > tempCamSett.txt <<EOF
...
EOF

OPT_CamSett="--CamSett-file $(pwd)/tempCamSett.txt"

FFMPEG_EXTRACT_FILTER=""

MOVIE_TO_FRAME_DIV=1 #used by the pipe architecture, but not yet here.
MOVIE_SCALE_OPTION="--movie-scale 1"
PIXPROC_SCALE_OPTION="--pixproc-scale 1"
USER_SCALE_OPTION="--user-scale 1"
OTHER_OPTIONS="--camera-index 2"

RUN_EXPLANATION="Pre numbering and decimation."

