/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include "libmap.h"

int map_is_valid(map_t *map) {
  u_int16_t unpack_sig = map->drivers.Sig;
  return read_short(&unpack_sig) == DD_SIGNATURE;
}
