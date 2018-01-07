/*
 * ReqProc.h
 *
 *  Created on: Dec 7, 2017
 *      Author: Raghu
 */

#ifndef REQPROC_H_
#define REQPROC_H_

#include "jsmn.h"

int jsonget(const char *, jsmntok_t *, const char *, char *, int );
void ReqProc(char *,char *, int);


#endif /* REQPROC_H_ */
