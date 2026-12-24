#ifndef RESMGR_H
#define RESMGR_H

#include <sys/iofunc.h>
#include <sys/dispatch.h>

#define SIMSENSOR_PATH "/dev/simsensor"

int simsensor_attach(dispatch_t *dpp);

#endif