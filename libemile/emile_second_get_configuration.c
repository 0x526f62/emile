/*
 *
 * (c) 2005-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#include "emile.h"
#include "libemile.h"

int8_t* emile_second_get_configuration(int fd)
{
    int8_t* conf = NULL;
    emile_l2_header_t header;
    int ret;
    int size;
    u_int16_t unpack_conf_size; // unpack the struct conf_size
    u_int32_t unpack_signature; // unpack the struct signature

    memset(&header, 0, sizeof(header));

    ret = read(fd, &header, sizeof(header));
    unpack_signature = header.signature;
    if (!EMILE_COMPAT(EMILE_06_SIGNATURE, read_long(&unpack_signature))) {
        off_t offset;
        offset = lseek(fd, FIRST_LEVEL_SIZE, SEEK_SET);
        ret = read(fd, &header, sizeof(header));
        unpack_signature = header.signature;
        if (!EMILE_COMPAT(EMILE_06_SIGNATURE, read_long(&unpack_signature))) {
            lseek(fd, offset, SEEK_SET);
            return conf;
        }
    }

    if (ret != sizeof(header))
        return NULL;
    unpack_conf_size = header.conf_size;
    size = read_short(&unpack_conf_size);
    conf = (int8_t*)malloc(size);
    if (conf == NULL)
        return NULL;

    ret = read(fd, conf, size);
    if (ret != size) {
        free(conf);
        return NULL;
    }

    return conf;
}
