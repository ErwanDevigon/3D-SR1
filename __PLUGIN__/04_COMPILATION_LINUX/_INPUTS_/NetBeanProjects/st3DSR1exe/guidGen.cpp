/* 
 * File:   guidGen.cpp
 * Author: u
 * 
 * Created on December 1, 2010, 11:43 PM
 */

#include "guidGen.h"

guidGen * guidGen::_instance = 0;

guidGen::guidGen() : _guid(0) {

}


guidGen::~guidGen() {
}

unsigned long long guidGen::nextGuid() {
    return _guid++;
}

guidGen * guidGen::getInstance() {
    if (_instance == 0)
        _instance = new guidGen();

    return _instance;
}

