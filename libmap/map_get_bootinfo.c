/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include <string.h>
#include <sys/types.h>

#include "libmap.h"

int map_get_bootinfo(map_t *map, int *bootstart, int *bootsize, int *bootaddr,
                     int *bootentry, int *checksum, char *processor) {
  if (!map_is_valid(map))
    return -1;
  u_int32_t unpack_LgBootStart = map->partition.LgBootStart;
  u_int32_t unpack_BootSize = map->partition.BootSize;
  u_int32_t unpack_BootAddr = map->partition.BootAddr;
  u_int32_t unpack_BootEntry = map->partition.BootEntry;
  u_int32_t unpack_BootCksum = map->partition.BootCksum;
  *bootstart = read_long(&unpack_LgBootStart);
  *bootsize = read_long(&unpack_BootSize);
  *bootaddr = read_long(&unpack_BootAddr);
  *bootentry = read_long(&unpack_BootEntry);
  *checksum = read_long(&unpack_BootCksum);
  strcpy(processor, map->partition.Processor);

  return 0;
}
