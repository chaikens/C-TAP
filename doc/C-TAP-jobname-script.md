

# The `C-TAP-<jobname>.sh` script to run our algorithm 

A **job** run of a **jobscript** described below is one or more (numbered) runs on one or more movies, with common parameter and possibly movie choice settings encoded in this script. It is implemented by "source inclusion" of bash code from files named `code-*.h.sh`, compiled C++ programs, and required utilities `ffmpeg` and `imagemagick`.  The jobscript automatically runs `make` to compile our programs if necessary. Hence a Unix C++ development environment is also required.  However, we intend that little Unix knowledge beyond editing bash script text files (**NOT WORD PROCESSING**) and giving Unix commands in a terminal window is needed.

## To use

Make a copy whose name incorporates your choice of **jobname**. 

Edit it to check and make any revision of algorithm settings, and possibly non-default locations for your system to handle large files. 

Specify the movies either by editing the filename or bash glob pattern expression in the script; or giving that as an argument when you invoke the script. (Argument file lists or globs take precedence over movie selections edited into the script.)

We have tried to simplify ordinary usage by expecting all input choices, options to specify auxiliary large storage locations, and parameter settings to be done only by editing jobscript copies.  Please let us know if you had to modify anything else, especially if you think it would be better for that to be done automatically or by us.

Use the command `chmod 755 C-TAP-<jobname>.sh` to make your edited script executable, and run it by commanding: (a "glob" is a shell expression like `prename*.mp4` that expands to a sequence of file names.)

	./C-TAP-<jobname>.sh [optional movie file names or glob]

During any script execution, the algorithm will be run once on each of the one or more specified movies. Each running of the algorithm on one movie will be assigned a **run number** denoted by `<n>` below, consecutively. So completely separate records of runs with different parameters on the same movie will be kept, which facilitates exploring their differences.

Tip: If your job processed many movies, but you want to redo just one, you can command that simply by giving that movie's file name as the argument to the jobscript.

Script executions can be terminated with no harm to previously written results by typing the Unix `Control-c` combination; run numbered files will be retained. New runs on the same movie will be assigned the next run number. 

The jobscript creates directory named  `RESULTS-<jobname>` that will contain the following:

1 `movie.MOV.<n>` The movie of frames selected and classified into events by Phase1b. The event point is encircled in each frame.

`movie.MOV` Symbolic link to the movie (if any) resulting from the most recent run number.  Handy for selecting in movie viewer software that relies on filename extensions.

2  `C-TAP-<jobname>.sh.<n>` Copy of the jobscript ran for the given run number.

3   `movie.mp4.<n>` A symbolic link to the input movie.

4 `movie.cmds.<n>` Reports of the commands and their arguments and redirections invoked in the given numbered run.

5 `movie.log.<n>` Log of information, stdout and errors of commands. Also, use:

6 `movie.times.<n>` Outputs of the /usr/bin/time --verbose commands used to run programs. Besides performance information, program arguments (but not file redirections) are shown (more automatically than in `.cmds.`)

7 `movie.int.<n>` Output of Phase1a, which is input to Phase1b.

8 `movie.out.<n>` Output of Phase1b, from Phase1a input, used to define the events displayed in the "baby movie" below.

9 `movie.btmask.<n>` A bit array with 0's coding the pixels ignored by Phase1a because of cropping and exclusion zone settings.  Used for visualization.  Not very big and can be ignored.

10 `movie.v1b*.<n>` Files of data logs of inputs, internal and final results from verbose runs of Phase1b, or column headings for such files. Used for visualization. These are small relative to input and result movies and can be safely ignored.

### Starting Afresh
Do that by deleting your `RESULTS-<jobname>` directory and its contents with the command:

    rm -r RESULTS-<jobname>
    
(To git newbes) if you messed up files that were downloaded when you cloned our git repository, instead of deleting everything an cloning again, you can just command:

     git reset --hard HEAD
    

