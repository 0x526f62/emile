/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include "libmap.h"
#include <sys/types.h>

int map_get_driver_info(map_t *map, int number, int *block, int *size,
                        int *type) {
  if (!map_is_valid(map))
    return -1;

  if (number > map_get_driver_number(map))
    return -1;
  u_int32_t unpack_Block = map->drivers.DrvInfo[number].Block;
  u_int16_t unpack_Size = map->drivers.DrvInfo[number].Size;
  u_int16_t unpack_Type = map->drivers.DrvInfo[number].Type;
  *block = read_long(&unpack_Block);
  *size = read_short(&unpack_Size);
  *type = read_short(&unpack_Type);

  return 0;
}
