/*
 *
 * (c) 2005-2007 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

// #include "bootblock.h"
#include "emile.h"
#include "libemile.h"

int emile_second_set_configuration(int fd, int8_t* configuration)
{
    emile_l2_header_t header;
    int ret;
    int size;
    int len;
    //    off_t offset;  Inline the dec
    char* buf;
    u_int16_t unpack_conf_size; // unpack the struct conf_size
    u_int32_t unpack_signature; // unpack the struct signature

    if (configuration == NULL)
        return EEMILE_CANNOT_READ_SECOND;

    len = strlen((char*)configuration) + 1; /* + 1 for ending 0 */

    memset(&header, 0, sizeof(header));

    ret = read(fd, &header, sizeof(header));
    unpack_signature = header.signature;
    if (!EMILE_COMPAT(EMILE_06_SIGNATURE, read_long(&unpack_signature))) {
        off_t offset = lseek(fd, FIRST_LEVEL_SIZE, SEEK_SET);
        if (offset == (off_t)-1) { };
        ret = read(fd, &header, sizeof(header));
        unpack_signature = header.signature;
        if (!EMILE_COMPAT(EMILE_06_SIGNATURE, read_long(&unpack_signature)))
            return EEMILE_INVALID_SECOND;
    }

    if (ret != sizeof(header))
        return EEMILE_CANNOT_READ_SECOND;
    unpack_conf_size = header.conf_size;
    size = read_short(&unpack_conf_size);
    if (len > size)
        return EEMILE_INVALID_SECOND;

    buf = malloc(size);
    memset(buf, 0, size);
    memcpy(buf, configuration, len);

    ret = write(fd, buf, size);
    if (ret != size)
        return EEMILE_CANNOT_WRITE_SECOND;
    free(buf);

    return 0;
}
