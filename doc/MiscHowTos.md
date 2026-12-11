# Misc HowTos

## Rerun a previous job

Copy from the RESULTS-jobname directory the file C-TAP-jobname.sh.N to ../C-TAP-newjobname.sh

Make ../C-TAP-newjobname.sh executable (chmod 755 C-TAP-newjobname.sh)

Run it; dir RESULTS-newjobname.sh will be created if necessary.

You can then edit `C-TAP-newjobname.sh` to experiment further.

## Shorten a movie

We've found the movie editor flowblade adds some duplicate frames when it renders.

A more reliable method is to observe the range of frame numbers you want using flowblade, or ffplay if frame numbers have been drawn. Then do: 

`sub-mov-fromframe-to.sh [dir/]movie_name.mp4 Nfrom Nto` which will create the shortened movie named `[dir/]SubNfrom-Ntomovie_name.mp4`

