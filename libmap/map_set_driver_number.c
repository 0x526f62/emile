/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include "libmap.h"
#include <stddef.h>
#include <sys/types.h>

int map_set_driver_number(map_t *map, int number) {
  if (!map_is_valid(map))
    return -1;

  if (number >= DD_MAX_DRIVER)
    return -1;

  set_packed_short_at(&map->drivers,
                      offsetof(struct DriverDescriptor, DrvrCount), number);

  return 0;
}
