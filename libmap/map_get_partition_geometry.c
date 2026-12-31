/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include "libmap.h"

int map_get_partition_geometry(map_t *map, int *start, int *count) {
  if (!map_partition_is_valid(map))
    return -1;

  u_int32_t unpack_PyPartStart = map->partition.PyPartStart;
  u_int32_t unpack_PartBlkCnt = map->partition.PartBlkCnt;
  *start = read_long(&unpack_PyPartStart);
  *count = read_long(&unpack_PartBlkCnt);

  return 0;
}
