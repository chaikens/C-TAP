/**  FLIRanalysisPhase1aCamXPipeOpt.cpp, compiled to Phase1aPipeOpt

/////////////////////in the Pipe version editing in progress://///////////

   $ Phase1APipeOpt --pipeline StartFrameNumber NumberOfFrames CloudCover(not used)
     < (pipe or file containing a concatenation of bitmaps).
     > (pipe or file or maybe tee for .int result)

   $ Phase1aPipeOpt StartFrameNumber NumberOfFrames CloudCover(not used)
     > (pipe or file or maybe tee for .int result)
    It reads files named successively thumb000sss.bmp, ... from the bitmaps
    dir, where sss is the StartFrameNumber, say here of 
    exactly 3 decimal digits.
    The default bitmaps dir is ./bitmaps which the --bitmaps-dir changes

   Other common options:
   [--movie-scale M][--pixproc-scale P]--user-scale U]
    See scaling below.
  
   [--no-crop]  Loop over all pixels is unrestricted 
      (exclusion zones still apply.)

   [--bitmaps-dir dir] When --pipeline is NOT given, THEN frames are input 
                 from a directory of thumbdddddd.bmp
                 flies rather than stdin.
                 This overrides the default directory ./bitmaps

                 Good when a large, fast filesystem is used in addition
                 to the holder of our software, or when repeated analysis
                 should be done on the same extracted frames.

   [--CamSett-file file] makes it read parameters from a given 
                  CamSett.txt format file.  Otherwise, it reads 
                  ./CamSett.txt from the current working dir.  (It
                   no longer rewrites file by appending the camera name.)

                    Overrides default ./CamSett.txt  See documenatation
                    and reports from Phase1b.   
                    Settings architecture still under development.
   
   [--write-mask-file filename] Writes a file of the row-by-row bit string
                    with 1 for each non-clipped or exclusion zoned pixel.
                    This is useful for later visualization and statistical
                    re-analysis of the image. (These are easily handled by numpy.)

   [--verbose]   Used for debugging.

   It writes to stdout a one line report for each adjacent 
   pairs of frames. The index at each line beginning
   is of the 2nd frame of the pair, so the first index
   is start_frame_no. + 1.  The current script calls this
   program once (per movie) with start_frame_no. = 0.

   Also, error reports written to stderr before exit.

   If there are more frames than number_of_frames_to_process,
   processing stops after the last frame.

    WHEN the --pipeline option is given, version reads a concatenation of
   .bmp (54 byte header) files 
    from fd 0.  It finishes either after processing 
    NumberOfFrames or EOF on fd 0. A double buffered (although 
    single thread) strategy is used, so each image is read only once.
    Memory use does not grow with number of frames.

    It gets the (width)x(height) resolution from the first image and fails
    if a subsequent image has different resolution.

    There are no other external non-standard dependencies or effects.
//////////////////////////////////////////////////////////////////////
*/

/**
/////////////////////scaling stuff///////////////////////////////////
 new scaling parameters!
 --movie-scale Mscale scale for original movie (or group) linear resolution
 --pixproc-scale Pscale for pixel processing 
 --user-scale  Uscale for specifying cropping, exclusion regions and
                          maybe eventually data analysis

 The scaling issue was raised because the DroneCalib1 movie
 is in 3840x2080 resolution, original C-TAP extracted half-resolution
 1920x1040 frames, and Custom (hardcoded and coded in CamSett.txt)
 selected clipping coordinates were
 specified in terms of the lower resolution frame coordinates.
 So, when we were able to process the movie with full resolution
 frames using pipelined extraction, the clipping cooridinates
 had to be doubled.  This is implemented below by the above scaling parmeters.

 In this case, the global UtoPmult=2.
 (Generally, UtoP=Pscale/Uscale which currently must have no roundoff.).
 The function UtoP(c) returns UtoPmult*c.
 Finally, the hard coded constants (among others) are first passed through
 UtoP(), in


//static bool ezDroneCalib1( pixCoord ii, pixCoord jj ) {
//  return (ii < UtoP(73) ) && (jj > UtoP(1568) );

// The CROP_[XY][IF] are user parameters.  The original code
// compared Pixel coord. with these CROP values.  Therefore,
// for the scaling version, we instead do the comparisons with
// UtoP(CROP..) values

// example of coded parameters.  We leave this alone.
//CROP_YF = 1249 //restricting more than 1920
//#ifdef Custom
//CROP_XF = 1080
//
// but the pixel loop limits are
// horizontal dir [0 <= UtoP(CROP_YI) <= x <= UtoP(CROP_YF) < width)
// vertical dir [0 <= UtoP(CROP_XI) <= y <= UtoP(CROP_XF) < height)
// (We may in the future rename the crop parameters.)


Thus, the May 2026 4-way comparison,
 HalfDecimated : --movie-scale 1 --pixproc-scale 1 --user-scale 1
 Full          : --movie-scale 2 --pixproc-scale 2 --user-scale 1
Remember, the original and current C-TAP half-scaled the movie and
used the resulting scaled pixels for crop specifications, exclusion zones
and result .int and .out files.

 Now, we'll try out the idea that:
 There should be 3 types for coordintes:
 MCoord -- used in the job's input movie files
 UCoord -- users specify crop limits and exclusion zones
           and similar features in terms of these
 PCoord -- Pixel or Processing Coordinates, used in
           individual processing stages, for now, Phase1a and b.
Eventually these might be implemented by C++ classes, say
with a common parent named Coord; but, most importantly,
each contains a common CoordInfo object that encodes
how the unsigned int (uint16) internal data in each object, as an instance
of which of the 3 classes it belongs to, should be converted
(by some sort of scaling) to objects of one of the other classes.

 But for now,
 scaleCD will be a keyword in comments about what conversions
should apply.  So, we can test and scope out a good, flexible object
oriented design.  No new types will be introduced as we try to
finish the April 2026 4-way comparison project on 3840x2080 movies,
with properties given by camera name Custom

Unfortunately, what we aim for April 2026 is .out files in terms of
the Pcoord's of Stage1b, used as such for the baby movies built out
our extracted (full or half resolution) movies, and will be double
the full frame runs compared to the half-frame runs.

                            LOOK AT LINES BELOW IN A 150-char WIDE SCREEN

                                                     concept----V         V------execution
 __Current__(so I can change now!) CamSett and excl zone params:Ucoord(=(1/2)Mcoord in April 2026):


                             concept----V         V------execution
    [cropping &/or exclus zones]---->Ucoord(=(1/2)Mcoord)--->V              /-->Matt      /-->Matt
Movie-->Mcoord--->Extract(1=Full OR 1/2=Half)--->Pcoord--->Phase1a--->Pcoord/----->Phase2/------->C-TAP,ImageMagik,ffmpeg---->Pcoord--->BabyMovie
[.bmp  ext OR YUV-pipe]/                     \---Pcoord----------------------------------------------^
 so soooo Phase1a HERE should think what we hard-coded in our ezDroneCalib1()
 are Ucoords!!
So, also, in this primative time, the .int, .out and Baby outputs are in Pcoords, NOT Ucoords.
If the .bmp/.yuv pipe consistency continues to manifest, we will have to straightforwardly translate the Pcoords in .int and .out
to some common Ucoord, for the future machine learning level work.

 A little background: When I got the .bmp, Fullframe try working on DroneShort1, I had to use an exclusion zone
 around the date/time display in order to get a better result; whilst no need for Half-frame--this might have done cropping,
 don't know for sure.  In the full frame try, CTAP got badly distracted by the date-time display. 

 We really want to vary Processing resolutions.  Mcoords don't change.
  So, Mcoord <---> Pcoord must vary at runtime
 So, if we want Ucoords to be fixed, Pcoord<---->Ucoord must vary at runtime.

 In this case, the global UtoPmult=2.
 (Generally, UtoP=Pscale/Uscale which currently must have no roundoff.).
 The function UtoP(c) returns UtoPmult*c.

 Finally, the hard coded constants (among others) are first passed through
 UtoP(), in

//static bool ezDroneCalib1( pixCoord ii, pixCoord jj ) {
//  return (ii < UtoP(73) ) && (jj > UtoP(1568) );

//UtoP(CROP_YF) = UtoP(1249) //restricting more than 1920
//#ifdef Custom
//UtoP(CROP_XF) = UtoP(1080)

*/


// Camera settings will eventually be systematized.
// For now, defining this macro makes only Custom be used.
#define Custom
/* When Custom is defined, 
   (1) global variable std::string camera = "Custom"

   (2) code in main() unconditionally 
       sets CROP_{X,Y}{I,F} from CamSett.txt.
       See comments abt CROP. scaleCD

   (3) Mysterious (buggy?) line which does nothing is compiled
       before computing the differences:
   
      #ifdef Custom
	if ( false ) ExclusionZone = true;
      #endif
*/ 

//might be modified by get_our_options()
pixCoord Mscale = 1; //original movies //So far we DO NOT USE THIS!
pixCoord Pscale = 1; //pixel processing
pixCoord Uscale = 1; //user specification of clipping and exclusion zones

//Comments and choices for now, during the Apr 2026 4-way comparison project:


//Design issues: Should cropping and exclusion zone specifying
//be in terms of the original movie collection pixel coodinates,
//or a resolution-free floating point coordinate system, like
//  [0.0, 1.0] X [0.0, AspectRatio]
//
// Another choice, handle integer data like (width,height)=(w,h) as
// homogeneous coods.
// That means (sw,sh) is equivalent to (tw,tw) for
// "suitable" s, t. (Perhaps that means s, t have enough divisors so
// (w/s)*s = (w/t)*t  and (h/s)*s = (h/t)*t etc.?)
//
// Or perhaps (w, h, s) actual homogeneous coords; carry s around.
// That will really simplify and make more reliable calculations
// for non-rectilinear exclusion zones!  (Don't think so for now
// except internal to ezfun coding; since only pixel coords are
// passed to later phases
//

//For the April 2026 comparison project:
// The below 4 CROP_* varable values will in the scale of the
//coord system used in the .bmp images Phase1a is processing.
//
//The unsigned constant, program parameter, or Sett
//file values before comparisons will be in the HALF SCALING our
//movies' original coordinate system, because that is what the
//earliest C-TAP software did.  It used ffmpeg to extract half-width/height
//frames for in order to limit .bmp frame storage to feasible
//capacities.  
//The handy function UtoP() be coded around every User coordinate
//to scale it for comparison to pixCoords in the .bmp 
//

//scaleCD
//By the way, halving the resolution of the images
// will 1/4 the \Theta(length*width) runtime of Phase1a.
//


// CROP_* variables 
//scaleCD
//Decision remade: they are Uscale.
// The constants and CamSett data used to set them are first scaled
// from Uscale to Pscale before USE.

//Declare these globals undefined so we set them with a function
//instead of compile time selected initializers
//
//Caution: The current names clash with some ituition about horiz vs vertical.
//  We clarify
//
// The Pixel coordinate system in which these are interpreted
// is that of Microsoft .bmp images:
// 0 <= x < width,  [0,width)  is the range of horiz. coods. LEFT to RIGHT
// 0 <= y < height, [0,height) is the range of verti. coods. BOTTOM to TOP
//
// The Pixel coordinate system used for Phase1.out lines uses the
// more conventional TOP to BOTTOM ordering for the vertical cooridinate.

pixCoord CROP_YI, /*UtoP(CROP_YI) is the closed LEFT edge boundary.  
		  //Initial HORIZONTAL COORDINATE, it's for the
		  //vertical line that's the left edge inclusively
		  //of the (i.e., closed) effective, non-cropped region.
		  //UtoP(CROP_YI) == x is the eq. of the LEFT edge
		  */
  CROP_YF, /*Normally, it is even.
           //UtoP(CROP_YF) is the open RIGHT edge boundary. 
	   //This is the < upper bound for the horiz. loop.
	   //(Scaled CROP_YF)-1 == x is the eq. of the (vertical) RIGHT edge
	   //of the (closed) effective, non-cropped region.
           */

  CROP_XI, /*UtoP(CROP_XI) is the closed TOP edge boundary.
	 //Initial VERTICAL COORINATE, it's for the 
	 //horiz  line that's the TOP edge inclusively
	 //of the (closed) effective, non-cropped region.
	 //UtoP(CROP_XI) == y is the eq. of the TOP edge
	 */
  CROP_XF; /*Normally, it is even.
	   //UtoP(CROP_XF) is the open BOTTOM edge boundary.
           //This is the < upper bound for the horiz. loop.
	   //UtoP(CROP_XF)-1 == y is the eq. of the (horiz.) BOTTOM edge
	   //of the (closed) effective, non-cropped region.
	   */

/* So, in terms of USER COORDS ((horiz)x,(vert, top-to-bot)y) locates a pixel in the effective region
   IFF
   CROP_YI <= x < CROP_YF AND CROP_XI <= y < CROP_XF
   (which is confusing to some of us)
*/

//scaleCD -- Dec 2026 do all scaling calc. in float so that
//the same code handles factors 2.0 and 0.5 
float UtoPmult; //Undefined, set in runtime after option processing.
pixCoord UtoP( float c ) { return (pixCoord)( UtoPmult*c ); }
//        hummpfff.. watch out, cast has > precedence than mult!

//Don't bother inlining or
// worse, compile-time configuration!  Today's optimizing compilers and
// out-of-ording, cached, pipelined CPU/ALUs make such hand tricks
// insignificant.  But, it's possible that separate cropping is
// more efficient than including that in exclusion zone functions,
// since cropping can REDUCE THE RANGE OF THE MAIN LOOP
// by \Theta(length*width).

static bool ezDroneCalib1( pixCoord ii, pixCoord jj ) {
  return (ii < UtoP(73) ) && (jj > UtoP(1568) );
  //         ^                ^
  //         |                |
  //         |                |-- Right of a vertical line
  //         |                    near the left edge.
  //---------^ Above line 73 pix down from top
  //Exclude the upper right date-time exhibit
  //These coords are wrt the 1920x1040 frame, which is 1/2 the original
  //DroneCalib1.mp4 (and DroneShort1.mp4) movies.
  //1920x1040 is in Ucoord for this series of movies.
}

////////////////////Phase 1 B//////////////////////////////////


/** FLIRanalysisPhase1bCamXPipeOpt.cpp compiled to Phase1bPipeOut 

Writes result to put in .out file to stdout.

Information report we should save, and errors, are written to stderr.

Literature ref: 
Section 3.2.1 on image analysis for UAP research starting on page 11 of https://arxiv.org/pdf/2312.00558

  FLIRanalysisPhase1bCamXPipeOpt.cpp, compiled to Phase1bPipeOpt

  $ Phase1bPipeOpt [other options]                \
                   input_filename(.int)           \
                   max_number_of_lines_to_process \
		   level			  

  It's OK if the input has fewer lines than max_number_of_lines_to_process.

  [--pipeline option reports an error and is ignored.  To pipe input,
     use say PIPE.int for input_filename and a named pipe made by 
     mknod PIPE.int p to pipe input data to.] 

  Other options:
  [--CamSett-file filename] 
  makes it read parameters from a given CamSett.txt format file.
  Otherwise, it reads CamSett.txt from the current working dir.

  [--movie-scale M][--pixproc-scale P][--user-scale U]
  See Phase1a These might be used here in the future, since they
  apply to settings like CROP_** and may apply to further use of 
  our output.

  [--verbose] ignored for now, may be used again.

  [--include-1a-lines] The 1a line corresponding to a reported frame pair
  is included in the output, with # in front and the prob[i] at the end.
  (For analysis of Phase1b, this restored originally commented out code.)

  (We no longer rewrite Camsett.txt)  

  Phase1bPipeOut writes to stdout a one line report for each "golden event"
  Pixel coodinates (whose meaning of course depends on image resolution)
  are (apparently) not used in the calculation, but they are passed into
  reports.

  It writes informative messages to stderr. (Should we retain those better?)
   (still looking) There are no other external non-standard dependencies or
    effects.

Explanation of input, saved in (for now) moviename.int file:

- MV.int text file result of analyzing pixel value differences at common coordinate.
  
  example::

    1 34 1908 802 34 1908 802 34 1908 802 -30 1247 858 -30
    1247 858 -30 1247 858 4 4 4 7 7 7 21

    2 38 1800 872 38 1800 872 38 1800 872 -28 1682 790 -28 1682 790 -28
    1682 790 8 8 8 4 4 4 24

    3 31 43 522 31 43 522 31 43 522 -32 1005 370 -32 1005 370 -32 1005 370
    6 6 6 4 4 4 18

  shown grouped and explained::

+-----------------------------------------------------------------------------+
| data[j] index below used to read in the .int file                           |
| store[i][MaxNumFrames] store is the array of vectors storing .int in memory.|
+----------+---------------+--------------------------------------------------+
| j        |example val(s) |     explanation                                  |
+----------+---------------+--------------------------------------------------+
| 0        |     4         | difference frame number from Frame_i-Frame_(i-1) |
+----------+---------------+--------------------------------------------------+
|1 2-3     | 34 721 676    | max pos differences                              |
|4 5-6     | 34 721 676    | for each color in rgb order,                     |
|7 8-9     | 34 721 676    |   (diff value) (x-coord) (y-coord) of one place  |
|          |               |                where this difference occurs      |
|----------+---------------+--------------------------------------------------+
|10 11-12  | -34 1851 744  | min neg differences                              |
|13 14-15  | -34 1851 744  |    ditto                                         |
|16 17-18  | -34 1851 744  |                                                  |
+----------+---------------+--------------------------------------------------+
|19 20-21  | 4 4 4         | numbers of times a pix diff is within the        |
|22 23-24  | 5 5 5         | MainThr of a maximum difference                  |
|          |               | first line positives, 2nd negatives (rgb order)  |
+----------+------------------------------------------------------------------+
|   25     | 21            | number of (pixel,rgb diff)                       |
|          |               | for which |diff|>=SubThr                         |
+----------+---------------+--------------------------------------------------+

Explanation of output, going into moviename.out file, to
be visualized by drawing a circle on a frame  (from Matt's conversation, March 15, 2026:

The output lines correspond to a subsequence of frame-pairs (corresponding to lines in .int)
selected by this program.  As noted below, the lines are grouped into clusters.

  Each line corresponds to a one adjacent frame-pair event, as determined by the software.
  
  - cluster number  (may be repeated, clusters of events are numbered successively)
  - number of first frame  (of one event)
  - signed pixel intensity diff with max abs value
  - x, y coords of the pixel with diffs max abs value
  - naive bayisan classifier score range 0 to  1 corresponds to a 
    prediction quality ranging from garbage to a real thing.

*/

