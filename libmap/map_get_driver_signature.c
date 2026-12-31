/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include <stdio.h>
#include <string.h>

#include "libmap.h"

unsigned long map_get_driver_signature(map_t *map) {
  if (!map_partition_is_valid(map))
    return 0;
  u_int32_t unpacked_pad;
  memcpy(&unpacked_pad, map->partition.Pad, sizeof unpacked_pad);

  return read_long(&unpacked_pad);
}
