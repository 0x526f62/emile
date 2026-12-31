/*
 *
 * (c) 2004-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include <string.h>
#include <stddef.h>

#include "libmap.h"

/* used in set operations to avoid packed structure unaligned pointer values */
// TODO: make this a templated function??? that breaks c to cpp boundary tho?
void set_packed_long(struct Partition *p, size_t offset, u_int32_t value) {
  u_int32_t tmp;
  write_long(&tmp, value);
  memcpy((unsigned char *)p + offset, &tmp, sizeof tmp);
}
void set_packed_short(struct Partition *p, size_t offset, u_int16_t value) {
  u_int16_t tmp;
  write_short(&tmp, value);
  memcpy((unsigned char *)p + offset, &tmp, sizeof tmp);
}

int map_set_bootinfo(map_t *map, int bootstart, int bootsize, int bootaddr,
                     int bootentry, int checksum, char *processor) {
  if (!map_is_valid(map))
    return -1;
  set_packed_long(&map->partition, offsetof(struct Partition, LgBootStart),
                  (u_int32_t)bootstart);
  set_packed_long(&map->partition, offsetof(struct Partition, BootSize),
                  (u_int32_t)bootsize);
  set_packed_long(&map->partition, offsetof(struct Partition, BootAddr),
                  (u_int32_t)bootaddr);
  set_packed_long(&map->partition, offsetof(struct Partition, BootEntry),
                  (u_int32_t)bootentry);
  set_packed_long(&map->partition, offsetof(struct Partition, BootCksum),
                  (u_int32_t)checksum);
  memset(map->partition.Processor, 0, sizeof(map->partition.Processor));
  strcpy(map->partition.Processor, processor);

  return 0;
}
