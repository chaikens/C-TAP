# Program Map

## From the software archive or git repository, except (executable) files marked (B) are built.

* `C-TAP-<jobname>.sh` Top level script.  The repository has samples. You create scripts like them for each job.

* `Demo.sh`  (short) demo invocations of `C-TAP-<jobname>.sh` on `DroneShort1.mp4`

* `FrameExtractProcess/`  Development of frame extraction and .bmp processing
	
* `YUVToBMPStreamFilter` (B) converts stream of i420p YUV images to a stream of .bmps

* `yuvSelectMulti` (B) from streams of yuv images and increasing numbers, outputs the images whose numbers are given.

* `bmp.h, bmp.cpp` Header data types and utilities Microsoft classical (54 byte header) .bmp files; `bmp.h` defines BMclass which reads and writes .bmp data.

* `src`

	* `BabyPiper/` Source for `BabyFilter` which reads the movie's yuv image stream and FLIR'w Phase1b (.out) file, and selects the frames chosen by Phase1b and draws the circle in them specified by Phase1b.
	
	* `BitA.cpp`
	
	* `ezcores.sh`  shell script that restores old Linux behavior for storing the core file when a process crashes, that is a file named `core` is stored in cwd.  Requires root, so is run by sudo in 
	`SetupSourceMe`.  It's just convenient when debugging C/C++ code; letting sudo fail does no harm.

	* `OneYuv2OneBMP`(B)

* `semaphores/` Source for commands for using named semaphores.  Used to implement a non-default option to limit concurrency of baby movie making stages when concurrent C-TAP-jobname.sh jobs are run.

* `PP/` Preprocess: with ffmpeg on input movie `<name>.mp4`, draw orig frame numbers, reduce resolution, decimate, and write to `PP-<name>.mp4`.  Decimation is an FLIR algorithm step necessary when moving object speeds are too low.

	* `PPOneMovie.sh` Edit to specify ffmpeg call details.
   	* `PPDir.sh`
	
* `Graphics/`
	
* `Visualization/`
	
* `CamSett/`
	
* `doc/` 

* `BitA.h` Class to allocate a zero rectangular bit array, set one bit at a time,  write to a named file. 
	
* `EZbtraps.h` Class used by Phase1a to implement an exclusion zone consisting of a vertically parallel sequence of trapezoids based on the frame bottom. The file includes instructions using an SVG graphics editor like inkscape to construct and add exclusion zones to `F1a*.cpp`. 

* `SetupSourceMe` shell commands to set up convenience features and shell functions.

* `devel-experiments` trials of downloaded packages and experiments that are not referenced by the working software.
## Created by the software

* `m` When a job finishes its last movie, we put shell commands in this file so when the script
    exits, you can type `. m` to cd to the RESULT dir. and run ffplay to see the baby movie.
    
* `bmdir` Default dir. for .bmps created by the framefile architecture. We usually override this in `C-TAP-<jobname>.sh` to us a large file system.
	


