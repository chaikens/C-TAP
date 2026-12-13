# Misc HowTos

## Rerun a previous job

Copy from the RESULTS-jobname directory the file C-TAP-jobname.sh.N to ../C-TAP-newjobname.sh

Make ../C-TAP-newjobname.sh executable (chmod 755 C-TAP-newjobname.sh)

Run it; dir RESULTS-newjobname.sh will be created if necessary.

You can then edit `C-TAP-newjobname.sh` to experiment further.

## Shorten a movie

We've found the movie editor flowblade adds some duplicate frames when it renders.

A more reliable method is to observe the range of frame numbers you want using flowblade, or ffplay if frame numbers have been drawn. Then do: 

`ctb-submovie-fromframe-to.sh [dir/]movie_name.mp4 Nfrom Nto` which will create the shortened movie named `[dir/]SubNfrom-Ntomovie_name.mp4`

## Find and use our utilities

An assortment of utilities are named `bin/ctb-*`.  A handy way to display a menu and select one is to
put our `bin` in your shell' PATH:

    cd bin
    PATH=`pwd`:$PATH

and then, to find a utility, type `ctb-<TAB>` and your shell's completion function will display them. If it's unclear how to use one like `ctb-audio-remove.sh`, view the script with

    less `which ctb-audio-remove.sh`





