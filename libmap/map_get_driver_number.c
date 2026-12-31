/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include "libmap.h"
#include <sys/types.h>

int map_get_driver_number(map_t *map) {
  if (!map_is_valid(map))
    return -1;
  u_int16_t unpack_DrvrCount = map->drivers.DrvrCount;
  return read_short(&unpack_DrvrCount);
}
