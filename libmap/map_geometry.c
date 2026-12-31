/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include "libmap.h"
#include <sys/types.h>

int map_geometry(map_t *map, int *block_size, int *block_count) {
  if (!map_is_valid(map))
    return -1;
  u_int16_t unpack_BlkSize = map->drivers.BlkSize;
  u_int32_t unpack_BlkCount = map->drivers.BlkCount;
  *block_size = read_short(&unpack_BlkSize);
  *block_count = read_long(&unpack_BlkCount);

  return 0;
}
