#include "resmgr.h"

#include <sys/stat.h>

static resmgr_connect_funcs_t connect_funcs;
static resmgr_io_funcs_t io_funcs;
static iofunc_attr_t attr;

int simsensor_attach(dispatch_t *dpp) {
  iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs, _RESMGR_IO_NFUNCS,
                   &io_funcs);
  iofunc_attr_init(&attr, S_IFCHR | 0666, NULL, NULL);

  return resmgr_attach(dpp, NULL, SIMSENSOR_PATH, _FTYPE_ANY, 0, &connect_funcs,
                       &io_funcs, &attr);
}