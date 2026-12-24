#include "resmgr.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
  dispatch_t *dpp = dispatch_create();
  if (dpp == NULL) {
    perror("dispatch_create");
    return EXIT_FAILURE;
  }

  if (simsensor_attach(dpp) == -1) {
    perror("resmgr_attach");
    return EXIT_FAILURE;
  }

  dispatch_context_t *ctp = dispatch_context_alloc(dpp);
  if (ctp == NULL) {
    perror("dispatch_context_alloc");
    return EXIT_FAILURE;
  }

  printf("sim-sensor: ready at %s\n", SIMSENSOR_PATH);

  while (1) {
    ctp = dispatch_block(ctp);
    if (ctp == NULL) {
      perror("dispatch_block");
      return EXIT_FAILURE;
    }
    dispatch_handler(ctp);
  }
}