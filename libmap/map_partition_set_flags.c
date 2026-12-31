/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include "libmap.h"
#include <sys/types.h>

int map_partition_set_flags(map_t *map, int flags) {
  u_int32_t unpack_PartStatus = map->partition.PartStatus;
  write_long(&unpack_PartStatus, flags);

  return 0;
}
