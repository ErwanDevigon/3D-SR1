#ifndef ST3DSR1COMPUTE_H
#define ST3DSR1COMPUTE_H
/*Ce fichier contient des fonctions de calculs communes a MAYA et 3DSMAX*/

/*Defines connected input and output*/
/*Array of input id connected to the specified output of the node*/

#include <vector>

#define CONV_INPUT_ID(x) (x - 1)

#define NUMBER_OF_INPUT 37
#define NUMBER_OF_OUTPUT 26

float getOutput(size_t index, std::vector<float>& inputFloat);

#endif