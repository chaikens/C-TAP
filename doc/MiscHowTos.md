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
Here's a list of them:

    ctb-audio-remove.sh
    ctb-find-crops-ez.sh
    ctb-number-frames.sh
    ctb-show-frames-csv.sh
    ctb-show-streams-json.sh
    ctb-sound-out-dest-mp4s.sh
    ctb-submovie-fromframe-to.sh


## Watching progress

If your put `POPUP_PROGRESS_XTERMS=yes` in your jobscript, and your system has the `xterm` application
installed, `xterm` windows will pop up and dynamically display logs and output files.  

You can resize, move or exit them as other windows on your desktop. Their default sizes are small---make them wider to get a better view.  

Do `./killxterms` to get rid of them if necessary. 


Usually, the popped up xterms have grabbed the keyboard focus. This is annoying
if you're using your computer during CTAP processing.  You might try this
remedy:

    gsettings set org.gnome.desktop.wm.preferences focus-new-windows strict

We don't build it in because it affects overall window manager behavior. 
You could add this command to your jobscripts, or `code-HELPERS-DEFAULTS.sh`
if you like.


## When the jobscript finishes, view the last movie of a job run; what is the `m` file for?

Note the last message when a jobscript finished running.  If asked, type `yes` to get rid of progress popup `xterm` windows, or `no` to keep then.

In all cases, following the instruction to type `. m` or `source m` will cd to the results dir and run ffplay on the last output movie. (This is the only purpose of the `m` file.)









