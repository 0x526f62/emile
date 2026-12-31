/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include "libmap.h"

int map_partition_is_valid(map_t *map) {
  u_int16_t unpack_Sig = map->partition.Sig;
  return read_short(&unpack_Sig) == MAP_SIGNATURE;
}
