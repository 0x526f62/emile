/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include "libmap.h"

int map_partition_get_flags(map_t *map) {
  u_int32_t unpack_PartStatus = map->partition.PartStatus;
  return read_long(&unpack_PartStatus);
}
