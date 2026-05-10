#ifndef _JPEG_UTIL_H
#define _JPEG_UTIL_H

typedef void(*DIMSFUNC)(int,int);
typedef void(*ROWFUNC)(int,unsigned char*);
typedef unsigned char*(*GETROWFUNC) (int);

#endif
