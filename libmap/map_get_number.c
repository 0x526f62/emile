/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include "libmap.h"

int map_get_number(map_t *map) {
  u_int32_t unpack_MapBlkCnt = map->partition.MapBlkCnt;
  return read_long(&unpack_MapBlkCnt);
}
