

  * YUView's display (and other movie viewers and processors?) start at frame 0.  I verified that when
  a movie is framenumbered by ffmpeg's filter, the numbers, and YUView's display, begin at 0. 
  
  That filter is
  
  ```'drawtext=fontfile=arial.ttf:text=%{n}:x=(w-tw)-140:y=(2*lh)-80:fontcolor=white:box=1:boxcolor=0x00000099:fontsize=60'```

  * FLIR's .int file first line is for the difference (movie frame 1)-(movie frame 0)
has difference frame number 1 in the first field.  Our positive differences report intensity increases
from from the previous frame to the current one.


  * Beware: C++ and Python arrays begin at index 0.
  
  * FLIR's .out file gives in its first line event number 0.
  
  Looking at BEN427, hours 18-19.  The baby .MOV frame 0 shows original frame 4.
  
  The PP movie (in my computer at /media/seth/SilverOrig/PP-2025-04-27) which was numbered, resolution halved
  and decimated, has:
  

        YUVview fn  Orig fn (+# decimated out)
          0           1 (+1)
          1           2
          2           3
          3           4
          4           5
          5           6
          6           7
          7           8
          8          10 (+1)
          9          12 (+1)
          10         14 (+1)
          11         15 
          12         16
          13         18 (+1)
		  

  ```
  
  
  

