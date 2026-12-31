/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include "libmap.h"
#include <stddef.h>
#include <sys/types.h>
#include <string.h>
void set_packed_long_at(void *base, size_t offset, u_int32_t value) {
  u_int32_t tmp;
  write_long(&tmp, value);
  memcpy((unsigned char *)base + offset, &tmp, sizeof tmp);
}
void set_packed_short_at(void *base, size_t offset, u_int16_t value) {
  u_int16_t tmp;
  write_short(&tmp, value);
  memcpy((unsigned char *)base + offset, &tmp, sizeof tmp);
}

int map_set_driver_info(map_t *map, int number, int block, int size, int type) {
  if (!map_is_valid(map))
    return -1;

  if (number >= DD_MAX_DRIVER)
    return -1;
  size_t entry = offsetof(struct DriverDescriptor, DrvInfo) +
                 (size_t)number * sizeof map->drivers.DrvInfo[0];
  set_packed_long_at(&map->drivers, entry + offsetof(struct DriverInfo, Block),
                     (u_int32_t)block);
  set_packed_short_at(&map->drivers, entry + offsetof(struct DriverInfo, Size),
                      (u_int16_t)size);
  set_packed_short_at(&map->drivers, entry + offsetof(struct DriverInfo, Type),
                      (u_int16_t)type);

  return 0;
}
