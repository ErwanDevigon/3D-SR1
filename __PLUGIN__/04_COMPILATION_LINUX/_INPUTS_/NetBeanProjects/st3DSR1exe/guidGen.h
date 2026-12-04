/* 
 * File:   guidGen.h
 * Author: u
 *
 * Created on December 1, 2010, 11:43 PM
 */

#ifndef _GUIDGEN_H
#define	_GUIDGEN_H

class guidGen {
public:
    static guidGen * getInstance();

    unsigned long long nextGuid();
    virtual ~guidGen();
private:
    guidGen();

    static guidGen * _instance;

    unsigned long long _guid;
};

#endif	/* _GUIDGEN_H */

