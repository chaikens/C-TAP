Steps to run on a movie.

1. Make a copy of `C-TAP-generic.sh` with `generic` replace by the jobname you wish to use. For example:

    cp C-TAP-generic.sh C-TAP-short.sh

    chmod 755 C-TAP-short.sh

1. Run `util-find-crops-ez.sh` on the movie file. Locate the cursor at a point below which you want everything ignored; note its y-coodinate near (inkscape's) lower left corner.

    Edit that coordinate after `CROP_XF=<space>` in your `C-TAP-<jobname>.sh` script. For example:

    CROP_XF= 956

1. (If you are not creating an exclusion zone) continue editing so the script has this line: 

    PHASE1_OTHER_OPTIONS=" --camera-index 1"

    (This uses an exclusion zone that excludes the frame numbers that we draw at the 
upper left corners.)


 