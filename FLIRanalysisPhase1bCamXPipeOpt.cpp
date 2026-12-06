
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

#include <getopt.h>
#include <fstream>
#include <cstdio>
#include <iostream>
#include <algorithm>
#include <stdlib.h>
#include <cmath>
#include <math.h>
#include <vector>
#include <cassert>
#include <error.h>
using namespace std;

// Command line options.  Set when, early, main calls
static int get_our_options( int *argc, char **argv[]);
static int include_1a_lines = 0; //option restore original code's output

//defaults here, changeable by options
//scaling? will use this everywhere including width and height
typedef uint16_t pixCoord; //scaleCD
//
//Maybe, someday, the pixCoord type will be a C++ class, with
//useful member functions and supporting better type checking.
//
pixCoord Mscale = 1; //original movies
pixCoord Pscale = 1; //pixel processing
pixCoord Uscale = 1; //user specification of clipping and exclusion zones
const char *CamSett_file = "CamSett.txt"; //in cwd
char *Vf = 0; //from cmd line --verbose-file option
int pipeline = 0;  //option
//Setting of not supported yet.
//Only the Custom camera is used in this version of Phase1b
//But now, in Phase1a, we use camera_index to select the exclusion zone 
static char camera_cstring[] = "Custom"; 
string camera(camera_cstring);
  
//See ..Phase1a..cpp for more comments about issues, etc.

//scaling?  typedef unsigned short pixCoord; not done here
//The first big loop sets these array elts for each frame diff
vector<bool> SignalTruth;
double prob[555000];

char *mycmdname; //for printing error messages
int main ( int argc, char** argv ) {
  mycmdname = argv[0];
  get_our_options(&argc, &argv);

  ofstream Vs,VKeys,VGs,VGKeys;
  
  if(Vf) {
    string Vf_str(Vf);
    Vs.open(string(Vf)); //Vf_str);  //Verbose frame-by-frame C++ ostream
    VKeys.open(string(Vf).append(".key")); //Key for the above
    VGs.open(string(Vf).append(".global")); //Verbose Global
    VGKeys.open(string(Vf).append(".global.key")); //Key for the above
  }
  
  double data[26]; //for reading Phase1a .int data. Read as doubles but hard coded
  //casts are done to int types are done below.
  //
  // for --verbose-file <filename> we will store intermediate values in
  // vectors stored in the lengthening of  the original store array.
  const int nVs = 17; //A guess to be adjusted when done.
  vector<double> store[26+nVs]; //Store ALL Phase1a data. store[i] is the i'th column
  // when the .int file is printed.  Ditto about casting and use. See doc. above.
  //for storing that data, store[kind of data][which diff frame]
  //
  //(?Not very important) store[] starts at 0 but diff line numbers at the
  //start of each line begin at 1, for frame1-frame0.

  //Movie wide means. See below
  double GlobPixMean[7] = {0.,0.,0.,0.,0.,0.,0.};
  
  vector<double> CamSett;
  float FracYes;  //Camsett
  int RewFram;   //CamSett
  int ForFram;   //CamSett
  int FramBefNew;//CamSett
  int SubThr;    //CamSett, not used in 1a except for cerr messages

  //WARNING..CamSett format still depends on a fixed ordering of the numbers!
  FILE *CamSettfp = fopen(CamSett_file,"r");
  for ( int j = 0; j < 20; ++j ) {
    double temp;
    char line[80];   
    int ret = fscanf ( CamSettfp, "%s %lf", line, &temp );
    if( ret != 2) {
      error(1, 0, "Failed to read a <string> <number> Camsett pair from %s", CamSett_file);
    }
    CamSett.push_back(temp);
  }
  fclose(CamSettfp);

  if ( camera == "Custom" ) {
    SubThr = (int)CamSett[10];
    RewFram= (int)CamSett[11];
    ForFram =(int)CamSett[12];
    FramBefNew = (int)CamSett[13];
    FracYes = (float)CamSett[14];
  }
  else {
    RewFram = 100;
    ForFram = 320;
    FramBefNew = 320;
    SubThr = 20;
    FracYes = 0.07;
  }
  
  int smallestThr, biggestThr, smallestPix, biggestPix;
  if ( camera == "B1" || camera == "A3" ) { // "bad" camera
    smallestThr = 34;
    biggestThr = 54;
    smallestPix = 3;
    biggestPix = 30;
  }
  else if ( camera == "B3" || camera == "B4" ) { // "medium"-quality cam
    smallestThr = 0;
    biggestThr = 254;
    smallestPix = 0;
    biggestPix = 69; //set to min allowed for catching object starting at frame 41935 in camB3 (14_00-59-40). Line 197 makes this hist
  }
  else if ( camera == "A1" || camera == "A2" || camera == "A4" || camera == "B2" ) { // "good" camera
    smallestThr = 0;
    biggestThr = 254;
    smallestPix	= 0;
    biggestPix = 300; //200 is min allowed to catch object at 09:20:48-50am in CamA4 (July 15)
  }
  else {
    smallestThr = (int)CamSett[0];
    biggestThr = (int)CamSett[1];
    smallestPix = (int)CamSett[2];
    biggestPix = (int)CamSett[3];
  }

  //SubThr,RewFram,ForFram,FramBefNew,FracYes,smallestThr,biggestThr,smallestPix,biggestPix
  //are constant below.
  
  ifstream ifp(argv[1]);
  if(!ifp.is_open()) {
    //bad ugly C++ this failed to detect bad file. I hacked reading when loop index i==0
    cerr << "INFO: Phase1b data input file " << argv[1] << "failed" << endl;
    return 1;
  }
  long MaxNumFrames = atol(argv[2]); //maybe use as an upper limit for num diffs to process
                                  //when it is used as a filter.
  
  double level = atof(argv[3]);
  if ( level >= 0.979 && camera != "B1" ) {
    //WARNING THIS CODE RUNS NOW
    if ( camera == "B2" ) level = 0.999999999999; // the minimum allowed that doesn't make B2 collect too many events (16_21-57-25)
    else if ( camera == "B3" ) level = 0.9999999999;
    else if ( camera == "A3" ) level = 0.9999999; // 15_19-57-27 8:51:30-53pm (boat?)
    else if ( camera == "Custom" ) { ; }
    else level = 0.99999999999; // 11 9's
  }
  
  vector<double> SkewGauss(4); // "classic" values for the next line: ampl .633, mu 1.97, sig 1.89, skew 2.5
  if ( camera == "Custom" ) {
    SkewGauss[0] = CamSett[4]; //Amplitude
    SkewGauss[1] = CamSett[5]; //Xi, mu
    SkewGauss[2] = CamSett[6]; //Omega, sig
    SkewGauss[3] = CamSett[7]; //Alpha, skew
  }                                                                                                                                                                                                                                                                                                                                      
  else {
    SkewGauss[0] = 0.673;
    SkewGauss[1] = 2.;
    SkewGauss[2] = 2.;
    SkewGauss[3] = 2.0;
  }

/***********************************************
  From original CamSett.txt
Line0 Value=0(ignored Key =smallestThr=)
Line1 Value=254(ignored Key =biggestThr=)
Line2 Value=0(ignored Key =smallestPix=)
Line3 Value=67(ignored Key =biggestPix=)
Line4 Value=0.633(ignored Key =SkewGaussAmpl=)
Line5 Value=1.97(ignored Key =SkewGaussXi=)
Line6 Value=1.89(ignored Key =SkewGaussOmega=)
Line7 Value=2.5(ignored Key =SkewGaussAlpha=)
Line8 Value=0(ignored Key =NumPixAbvThrSumMin=)                                                                                   Line9 Value=3(ignored Key =NumPixAbvThrSumMax=)
Line10 Value=20(ignored Key =SubThr=)
Line11 Value=0(ignored Key =RewFram=)
Line12 Value=-2(ignored Key =ForFram=)
Line13 Value=1(ignored Key =FramBefNew=)
Line14 Value=1(ignored Key =FracYes=)
Line15 Value=100(ignored Key =CROP_XI=)
Line16 Value=900(ignored Key =CROP_XF=)
Line17 Value=0(ignored Key =CROP_YI=)
Line18 Value=1919(ignored Key =CROP_YF=)
Line19 Value=14(ignored Key =mainThreshold=)
  **************************************************/

  cerr << endl << endl << "INFO: Actual parameters used by " << mycmdname << endl;
  cerr << "SubThr=" << SubThr << endl;
  cerr << "RewFram=" << RewFram << endl;
  cerr << "ForFram=" << ForFram << endl;
  cerr << "FramBefNew=" << FramBefNew << endl;
  cerr << "FracYes=" << FracYes << endl;
  cerr << endl;
  cerr << "smallestThr=" << smallestThr << endl;
  cerr << "biggestThr=" << biggestThr << endl;
  cerr << "smallestPix=" << smallestPix << endl;
  cerr << "biggestPix=" << biggestPix << endl;
  cerr << endl;
  cerr << "Skew Gaussian Params:" << endl;
  cerr << "SkewGaussAmpl=SkewGauss[0]" << SkewGauss[0] << endl;
  cerr << "SkewGaussXi=SkewGauss[1]=" << SkewGauss[1] << endl;
  cerr << "SkewGaussOmega=SkewGauss[2]=" << SkewGauss[2] << endl;
  cerr << "SkewGaussAlpha=SkewGauss[3]=" << SkewGauss[3] << endl;
  cerr << endl;
  cerr << "level=Command argument[3]=" << level << endl;

  cerr << "NumPixAbvThrSumMin=" << CamSett[8] << endl;
  cerr << "NumPixAbvThrSumMax=" << CamSett[9] << endl << endl;
  
  if(Vf ) {
    //the first number, do not preceed by ", "
    VGs << SubThr ; //0
    VGKeys << "SubThr";
    VGs /*<< "RewFram="*/ << ", " << RewFram ; //1
    VGKeys << ", RewFram";
    VGs /*<< "ForFram="*/ << ", " << ForFram; //2
    VGKeys << ", ForFram";
    VGs /*<< "FramBefNew="*/ <<  ", " << FramBefNew; //3
    VGKeys << ", FramBeNew";
    VGs /*<< "FracYes="*/ << ", " << FracYes; //4
    VGKeys << ", FracYes";

    VGs /*<< "smallestThr="*/ << ", " <<  smallestThr; //5
    VGKeys << ", smallestThr";
    VGs /*<< "biggestThr="*/ << ", " <<  biggestThr;  //6
    VGKeys << ", biggestThr";
    VGs /*<< "smallestPix="*/ <<  ", " << smallestPix; //7
    VGKeys << ", smallestPix";
    VGs /*<< "biggestPix="*/ <<  ", " << biggestPix;  //8
    VGKeys << ", biggestPix";

    /*<< "Skew Gaussian Params:"*/
    VGs /*<< "SkewGaussAmpl"*/ << ", " <<  SkewGauss[0]; //9
    VGKeys << ", SkewGaussAmpl"; 
    VGs /*<< "SkewGaussXi"*/ <<  ", " << SkewGauss[1];  //10
    VGKeys << ", SkewGaussXi";
    VGs /*<< "SkewGaussOmega"*/ <<  ", " << SkewGauss[2]; //11
    VGKeys << ", SkewGaussOmega";
    VGs /*<< "SkewGaussAlpha"*/ <<  ", " << SkewGauss[3]; //12
    VGKeys << ", SkewGaussAlpha";
    VGs /*<< "level=Command argument[3]="*/ <<  ", " << level; //13
    VGKeys << ", level";

    VGs /*<< "NumPixAbvThrSumMin="*/ <<  ", " << CamSett[8];  //14
    VGKeys << ", NumPixAbvThrMin";
    VGs /*<< "NumPixAbvThrSumMax="*/ <<  ", " << CamSett[9];  //15
    VGKeys << ", NumPixAbvThrMax";

    //See below for adding mainThr=CamSett[19] at the end, since
    //I don't want to renumber the other global keys and I want
    //to display this in the visualizer.
    
  }


  long NumFrames = 0;

  //
  //First Frame-pair Loop
  //
  for ( int i = 0; i < MaxNumFrames; ++i ) {
    
    if (ifp >> data[0] >> data[1] >> data[2] >> data[3] >> data[4] >> data[5]
	>> data[6] >> data[7] >> data[8] >> data[9] >> data[10] >> data[11]
	>> data[12] >> data[13] >> data[14] >> data[15] >> data[16] >> data[17]
	>> data[18] >> data[19] >> data[20] >> data[21] >> data[22] >> data[23]
	>> data[24] >> data[25] )
      { //we read a proper line of data

	NumFrames++;
	
	GlobPixMean[0] += data[1];   //----------------------------------
	GlobPixMean[1] += data[4];   //for movie means of max pos diffs of each color
	GlobPixMean[2] += data[7];   //----------------------------------
	GlobPixMean[3] -= data[10];  //----------------------------------
	GlobPixMean[4] -= data[13];  //for movie means of max neg diffs of each color
	GlobPixMean[5] -= data[16];  //----------------------------------
	GlobPixMean[6] += data[25];  //for movie mean of count a diff is within SubThr of a max diff.
    
	for ( int j = 0; j < 26; ++j ) {
	  store[j].push_back(data[j]);  //store .int line in memory
	}
	for ( int j = 26; j < 26+nVs; ++j ) {
	  store[j].push_back(0);  //create vector entries for --verbose-file data
	}
      }
    else
      { //read of next or first line failed.
	if( i == 0 )
	  { //can't even read the first line!
	    cerr << "ERR: Phase1b Failure to read first line from " << argv[1] << endl;
	    cerr << "ERR: Phase1b Bad filename or wrong numberical format." << endl;
	    return 1;
	  }
	else
	  {
	    cerr << "INFO: Phase1b .int line reading reached EOF, OK for pipeline. We read " << NumFrames << endl;
	    break; //number of lines exceeds MaxNumFrames
	    //This is not an error when pipelining is used.
	  }
      }
  }
  // End of First Frame-pair loop.

  if (NumFrames == MaxNumFrames) {
    cerr << "INFO: Phase1b .int line reading stopped after reaching maximum param " << NumFrames << endl;
    //Is/will there be a use case when we request less than the max available?
  }
  ifp.close();
    
  //remember, NumFrames is our count.
  for ( int j = 0; j < 7; ++j )
    { GlobPixMean[j] /= double(NumFrames); }

  //These statistics are over the 6 {r,g,b} X {pos,neg} cases 

  double OverallAverage= (GlobPixMean[0]+GlobPixMean[1]+GlobPixMean[2]+GlobPixMean[3]+GlobPixMean[4]+GlobPixMean[5]) / 6.;
  double OverallStdDev = pow(OverallAverage-GlobPixMean[0],2.)+
                         pow(OverallAverage-GlobPixMean[1],2.)+
                         pow(OverallAverage-GlobPixMean[2],2.)+
                         pow(OverallAverage-GlobPixMean[3],2.)+
                         pow(OverallAverage-GlobPixMean[4],2.)+
                         pow(OverallAverage-GlobPixMean[5],2.);
  OverallStdDev /= 5.; OverallStdDev = sqrt(OverallStdDev);
  fprintf(stderr,
	  "\nRESULT: Grey(8-bit) pixel diff mu and sigma of %.1f +/- %.2f (units of 0-255)\n",
	  OverallAverage,
	  OverallStdDev);

  if(Vf) {
    VGs << ", " << OverallAverage << ", " << OverallStdDev;  //16, 17
    VGKeys << ", OverallAverage, OverallStdDev";}

  
  if(Vf){
    VGs << ", " << OverallAverage+OverallStdDev*floor(OverallStdDev)-0.5; //18
    VGKeys << ", (OverallAverage+OverallStdDev*floor(OverallStdDev)-0.5) [for MinThr calc]";
  }
  int MinThr = std::max(int(floor(OverallAverage+OverallStdDev*floor(OverallStdDev)-0.5)),smallestThr);
  if(Vf) {VGs << ", " << MinThr; VGKeys << ", MinThr"; } //19
  //33 for over-fit to initial test
  if ( MinThr > 43 && camera == "B1" ) MinThr = 43;
  int MaxThr = biggestThr;
  fprintf(stderr,
	  "RESULT: So, setting a minimum threshold of %.1f SIGMA = %i (so-called SUB threshold of %d)\n",
	  floor(OverallStdDev),
	  MinThr,
	  SubThr);
  
  fprintf(stderr,"RESULT: And setting a maximum threshold of %i\n",
	  MaxThr);
  
  double GlobPixSigma = 0.0;
  for ( int i = 0; i < NumFrames; ++i ) {
    GlobPixSigma += pow(GlobPixMean[6]-store[25][i],2.);
  }
  GlobPixSigma /= (double(NumFrames)-1.);
  GlobPixSigma = sqrt(GlobPixSigma);
  fprintf(stderr,"RESULT: The number of pixels above %d units is %.2f +/- %.2f\n",
	  SubThr,
	  GlobPixMean[6],
	  GlobPixSigma);

  if(Vf) {VGs << ", " << GlobPixSigma; VGKeys << ", GlobalPixSigma"; } //20

  if(Vf) {VGs << ", " << GlobPixMean[6]+1;  VGKeys << ", GlobalMean[6]+1 [for MinPix]"; } //21
  
  int MinPix = std::max(smallestPix,int(ceil(GlobPixMean[6]+1.)));
  if(Vf) {VGs << ", " << MinPix; VGKeys << ", MinPix"; } //22
  int MaxPix = biggestPix;  //CamSett
  
  while ( MaxPix <= MinPix ) {
    if ( camera == "B1" ) {
      cerr << "ERR: Phase1b exits since initial MaxPix > MinPix for camera B1." << endl;
      return 1;  //Exit with error when this happens for camera B1?
    }
    else
      MaxPix += 5;
  }

  if(Vf) {
    VGs << ", " << MaxPix; VGKeys << ", MaxPix";  //23
    VGs << ", " << CamSett[19] << endl; VGKeys << ", MainThr" << endl; //24
    //this value is not used in this file, there's no MainThr var (so far)
    //but is included so it can be visualized.  It controls what's counted
    //by Phase1a: for the 6 extremals, how many pix int diffs are within
    //MainThr of their max.
    //LAST entry to VGs.
  }
  
  fprintf(stderr,"RESULT: Minimum number of pixels allowed to be above the sub-threshold of %d is %d\n",SubThr,MinPix);
  fprintf(stderr,"RESULT: Maximum number of pixels allowed to be above the sub-threshold of %d is %d\n",SubThr,MaxPix);
  fprintf(stderr,"\n");
  
  //
  //The Second big loop here sets arrays double prob and bool SignalTruth for each frame diff.
  //
  for ( int i = 0; i < (NumFrames-1); ++i ) {
    
    unsigned long frameNum = (unsigned long)store[0][i];
    unsigned short maxR = (unsigned short)store[1][i];
    unsigned int xR = (unsigned int)store[2][i];
    unsigned int yR = (unsigned int)store[3][i];
    unsigned short maxG = (unsigned short)store[4][i];
    unsigned int xG = (unsigned int)store[5][i];
    unsigned int yG = (unsigned int)store[6][i];
    unsigned short maxB = (unsigned short)store[7][i];
    unsigned int xB = (unsigned int)store[8][i];
    unsigned int yB = (unsigned int)store[9][i];
    unsigned short maxr = (unsigned short)(-store[10][i]);
    unsigned int xr = (unsigned int)store[11][i];
    unsigned int yr = (unsigned int)store[12][i];
    unsigned short maxg = (unsigned short)(-store[13][i]);
    unsigned int xg = (unsigned int)store[14][i];
    unsigned int yg = (unsigned int)store[15][i];
    unsigned short maxb = (unsigned short)(-store[16][i]);
    unsigned int xb = (unsigned int)store[17][i];
    unsigned int yb = (unsigned int)store[18][i];
    unsigned short NumPixAbvThrR = (unsigned short)store[19][i];
    unsigned short NumPixAbvThrG = (unsigned short)store[20][i];
    unsigned short NumPixAbvThrB = (unsigned short)store[21][i];
    unsigned short NumPixAbvThrr = (unsigned short)store[22][i];
    unsigned short NumPixAbvThrg = (unsigned short)store[23][i];
    unsigned short NumPixAbvThrb = (unsigned short)store[24][i];
    
    unsigned int NumPixAbvThrSum = NumPixAbvThrR + NumPixAbvThrG + NumPixAbvThrB + NumPixAbvThrr + NumPixAbvThrg + NumPixAbvThrb;
    unsigned int NumPixAbvSubThrSum = (unsigned int)store[25][i];
    
    unsigned short AbsMax;
    { // maxine should be local.  Vector sort had been used as below but is not needed here to just find the max.
    vector<unsigned short> maxine = {maxR, maxG, maxB, maxr, maxg, maxb}; //all unsigned, see above.
    AbsMax = *max_element( maxine.begin(), maxine.end() ); 
    }

    //for verbose
    store[26+0][i]=AbsMax;

    //Calc AbsStdDev of our 6 max absolute color changes to score with our Skew Gaussian
    float AbsAvg = ( maxR + maxG + maxB + maxr + maxg + maxb ) / 6.;
    float AbsStdDev = ( maxR - AbsAvg ) * ( maxR - AbsAvg ) + ( maxG - AbsAvg ) * ( maxG - AbsAvg ) + ( maxB - AbsAvg ) * ( maxB - AbsAvg ) +
      ( maxr - AbsAvg ) * ( maxr - AbsAvg ) + ( maxg - AbsAvg ) * ( maxg - AbsAvg ) + ( maxb - AbsAvg ) * ( maxb - AbsAvg );
    AbsStdDev = sqrt ( AbsStdDev / 5. );
    
    //for verbose
    store[26+1][i] = AbsStdDev;
    //prob = 1 - OurSkewGaussian(AbsStdDev)
    
    prob[i] = 1. -
      SkewGauss[0]
      *exp( -0.5*(AbsStdDev-SkewGauss[1])*(AbsStdDev-SkewGauss[1])
	            /(SkewGauss[2]*SkewGauss[2])
	   )
      *( 1. + erf(SkewGauss[3]*(AbsStdDev-SkewGauss[1])/(SkewGauss[2]*sqrt(2.))) );

    //for verbose
    store[26+2][i] = prob[i];

    
    //prob is used to make the bool SignalTruth judgement
    //and 

    
    //
    // decision below depends on camera
    //
    // level is used only one time, here:
    //
    int probGTlevel = (prob[i] > level);
    //for verbose
    store[26+3][i] = probGTlevel;

    int AbsMaxGTMinThr = (AbsMax > MinThr);
    store[26+4][i] = AbsMaxGTMinThr;

    int AbsMaxLTMaxThr = (AbsMax < MaxThr);
    store[26+5][i] = AbsMaxLTMaxThr;

    int NumPixAbvSubThrSumGTMinPix = NumPixAbvSubThrSum > MinPix;
    store[26+6][i] = NumPixAbvSubThrSumGTMinPix;

    int NumPixAbvSubThrSumLTMaxPix = NumPixAbvSubThrSum < MaxPix;
    store[26+7][i] = NumPixAbvSubThrSumLTMaxPix;

    store[26+8][i] = NumPixAbvSubThrSum;

    int NumPixAbvThrSumMin = CamSett[8];
    int NumPixAbvThrSumMax = CamSett[9];

    int stnGTNumPixAbvThrSumMin = NumPixAbvThrSum > NumPixAbvThrSumMin;
    store[26+9][i] =  stnGTNumPixAbvThrSumMin;

    int stnLTNumPixAbvThrSumMax = NumPixAbvThrSum < NumPixAbvThrSumMax;
    store[26+10][i] =  stnLTNumPixAbvThrSumMax;
    
    if ( (probGTlevel &&
	  (AbsMaxGTMinThr && AbsMaxLTMaxThr) &&
	  NumPixAbvSubThrSumGTMinPix && NumPixAbvSubThrSumLTMaxPix)
	 || (NumPixAbvThrSum > 36 && NumPixAbvThrSum < 44 && camera == "B1")
	 || (NumPixAbvThrSum > 100 && (camera == "B3" || camera == "B4"))
	 || (camera == "Custom" && stnGTNumPixAbvThrSumMin && stnLTNumPixAbvThrSumMax ) )
      //.............................  NumPixAbvThrSumMin====^=0 ....  NumPixAbvThrSumMax====^=3

      {
      SignalTruth.push_back(true);
      store[26+11][i] = true;
    }
    else {
      SignalTruth.push_back(false);
      store[26+11][i] = false;
    }
  }  //end Second big diff frame loop on i
  
  
  //
  // Get ready for the Third Loop.  For DroneShort1 and other Spring 2026 work,
  // it too spans the whole movie.  It can be limited by RewFram and ForFram Camsetts
  //
  //used for non-Golden event output lines and to store
  //the extrema from Golden events 
  double previous[4] = {1.,256.,0.,0.};

  //Events are numbered beginning at 0.
  unsigned short int iEvtN = 0; // the global event number
  unsigned short FrameNum[2] = { 0, 0 }; if ( camera != "Custom" ) SignalTruth.erase(SignalTruth.begin());

  for ( int i = 0; i < NumFrames; i++ ) {
    //initial values to mean this frame is not in the RewFram ... NumFrames-ForFram-1 range.
    store[26+13][i] = -1; //NumBoolsDivRange
    store[26+14][i] = -1; //ManyBools
    store[26+15][i] = -1; //GoldnE
    store[26+16][i] = -1; //EvtN Last v1b line number == -1 for each frame not in an event.

    //refactor for ( int i = RewFram; i < (NumFrames-ForFram-2); ++i )
    if( (RewFram <= i) && (i < NumFrames-ForFram-2 )) {
    
	bool GoldenEvent = false;
	unsigned int NumBools = 0;

	if ( camera == "Custom" ) {
	  if ( SignalTruth[i] ) GoldenEvent = true;  //in current work
	}
	else {
	  if ( SignalTruth[i-1] ) GoldenEvent = true;
	}

	//in current work, RewFram=0 and ForFram=-2 ??
	for ( int j = -RewFram; j < ForFram; ++j ) {
	  if ( SignalTruth[i+j] ) ++NumBools; //used with "FracYes" below
	}

	store[26+12][i] = NumBools;
	//End of SignalTruth useage.

	float NumBoolsDivFRange = NumBools/float(ForFram+RewFram);
	int ManyBools = NumBoolsDivFRange > FracYes;
	
	store[26+13][i] = NumBoolsDivFRange;
	store[26+14][i] = ManyBools;
	store[26+15][i] = GoldenEvent;

	//LAST INDEX COUNTED BY nVs
	
	if ( GoldenEvent || ManyBools  ) 
	  {
	    unsigned short maxR = (unsigned short)store[1][i];
	    unsigned short maxG = (unsigned short)store[4][i];
	    unsigned short maxB = (unsigned short)store[7][i];
	    unsigned short maxr = (unsigned short)(-store[10][i]); //make positive, but, make neg when using it.
	    unsigned short maxg = (unsigned short)(-store[13][i]);

	    unsigned short maxb = (unsigned short)(-store[16][i]);
	    vector<short> extrema;
	    extrema.push_back(maxR); extrema.push_back(maxG); extrema.push_back(maxB); extrema.push_back(maxr); extrema.push_back(maxg); extrema.push_back(maxb);
	    std::sort(extrema.begin(),extrema.end()); unsigned short AbsMax = abs(extrema.back());
	
	    extrema.clear();
	    if ( AbsMax == maxR ) { extrema.push_back( maxR); extrema.push_back(store[2][i]); extrema.push_back(store[3][i]); }
	    else if ( AbsMax == maxG ) { extrema.push_back( maxG); extrema.push_back(store[5][i]); extrema.push_back(store[6][i]); }
	    else if ( AbsMax == maxB ) { extrema.push_back( maxB); extrema.push_back(store[8][i]); extrema.push_back(store[9][i]); }
	    else if ( AbsMax == maxr ) { extrema.push_back(-maxr); extrema.push_back(store[11][i]); extrema.push_back(store[12][i]); }
	    else if ( AbsMax == maxg ) { extrema.push_back(-maxg); extrema.push_back(store[14][i]); extrema.push_back(store[15][i]); }
	    else { extrema.push_back(-maxb); extrema.push_back(store[17][i]); extrema.push_back(store[18][i]); }

	    //extrema[0] = The (an) extreme PixIntDiff, SIGNED.
	    //extrema[1] = x-coord of the (a) pixel that has that extreme
	    //extrema[2] = y-coord of that.

	    FrameNum[1] = store[0][i];
	
	    if ( (FrameNum[1]-FrameNum[0]) > FramBefNew && FrameNum[0] != 0 ) ++iEvtN;

	    store[26+16][i] = iEvtN; 
	    //LAST INDEX COUNTED BY nVs
	    //If we don't get here, store[26+16][i] retains its initial value of -1 which means
	    //the frame is not in an event
	    static_assert(16==nVs-1,"16==nVs-1 fails, please recompile with nVs set properly.");
	    
	    FrameNum[0] = FrameNum[1];

	    //remember this (3rd loops) initial previous[4]={1., 256., 0.0, 0.0}

	    //output line: <event #> <frame diff #> <signed extreme PixIntDiff> <x-cood of extreme> <y-coord of extrene> <prob>

	    if ( !GoldenEvent )
	      {
		cout << iEvtN << "\t\t" << store[0][i] << "\t" << short(previous[0]) << "  "
		     << (unsigned short)previous[1] << " " << (unsigned short)previous[2]
		     << "\t" << previous[3] << endl;
	      }
	    else
	      {
		cout << iEvtN << "\t\t" << store[0][i] << "\t" << extrema[0] << "  " << extrema[1] << " " << extrema[2] << "\t" << prob[i] << endl;
		previous[3] = prob[i];
		previous[0] = double(extrema[0]);
		previous[1] = double(extrema[1]);
		previous[2] = double(extrema[2]);
	      }
	    if(include_1a_lines)
	      printf("#%.0f\t\t%.0f  %.0f %.0f\t%.0f  %.0f %.0f\t%.0f  %.0f %.0f\t\t%.0f  %.0f %.0f\t%.0f  %.0f %.0f\t%.0f  %.0f %.0f\t\t%.0f %.0f %.0f\t%.0f %.0f %.0f\t\t%.0f\t%.12f\n",store[0][i],
		     store[1][i],store[2][i],store[3][i],store[4][i],store[5][i],store[6][i],store[7][i],store[8][i],store[9][i],
		     store[10][i],store[11][i],store[12][i],store[13][i],store[14][i],store[15][i],store[16][i],store[17][i],store[18][i],
		     store[19][i],store[20][i],store[21][i],
		     store[22][i],store[23][i],store[24][i],store[25][i],prob[i]);
	  } /* if GoldenEvent || ManyBools */
      } /* if RewFram <= i < NumFrames-ForFram-2 */
  } /* for (int i = 0; i < NumFrames; i++) */

  if(Vf) {
    for( int i = 0; i < NumFrames; i++ ) {
      int j = 0;
      for ( ; j < 26+nVs-1  ; j++) {
	Vs << store[j][i] << ", ";
      }
      Vs << store[j][i] << endl;
    }
  }
  Vs.close();
  VKeys.close();
  VGs.close();
  VGKeys.close();

  return 0;
} /*main*/


static int get_our_options( int *argc, char **argv[])
{
  extern char *optarg; //globals from getopt and getopt_long
  extern int optind, opterr, optopt;

  int c;
  int digit_optind = 0;

  //Logic here adapted from man 3 getopt
  while (1) {
    int this_option_optind = optind ? optind : 1;
    int option_index = 0;
    static struct option long_options[] = {
      {"CamSett-file", required_argument, 0,  0 },     //0
      {"movie-scale",   required_argument, 0,  0 },    //1
      {"pixproc-scale", required_argument, 0, 0 },     //2
      {"user-scale",    required_argument, 0, 0 },     //3
      {"pipeline",    no_argument, &pipeline, 1 },     //4
      {"verbose-file",    required_argument, 0, 0 },   //5 give file of all intermediates for Visualization
      {"no-crop",    no_argument, 0, 0 },              //6 ignored, compat w Phase1a
      {"camera-index",    required_argument, 0, 0 },         //7 ignored, compat w Phase1a
      {"include-1a-lines", no_argument, &include_1a_lines, 1 },  //8
      {0,         0,                 0,  0 }
      //but we won't accept a --bitmaps-dir, at least yet..
    };
    c = getopt_long( *argc, *argv, "",
		    long_options, &option_index);
    if (c == -1)
      break;

    switch (c) {
    case 0:
      switch (option_index) {
      case 0: CamSett_file = optarg;
	break;
      case 1: Mscale = atoi(optarg);
	break;
      case 2: Pscale = atoi(optarg);
	break;
      case 3: Uscale = atoi(optarg);
	break;
      case 4: fprintf(stderr, "%s Ignores Option --pipeline. Use PIPE.int instead.\n", (*argv)[0]);
	break;
      case 5: Vf = optarg;
	break;
      }
    }
  }

  char *cmd = (*argv)[0];
  *argc = *argc - (optind - 1);
  *argv = *argv + (optind - 1);
  (*argv)[0] = cmd;

  return 0;
}
