#echo SOURCED: code-MOVIES.h.sh

#####################################################################################
#Use files given as a command line argument.                                        #
if (( $# ))                                                                         #
then                                                                                #
    echo Movies will be script arguments, must end with .$ext                       #
    echo $@                                                                         #
    movie_files=$(realpath $@)                                                      #
fi                                                                                  #
#####################################################################################

