static __attribute__((used)) char* rcsid = "$CVSHeader$";
/*
 *
 * (c) 2004 Laurent Vivier <Laurent@lvivier.info>
 *
 */

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

#include "libemile.h"
#include "emile.h"
#include "bootblock.h"

int emile_first_get_param(int fd, int *drive_num, int *second_offset, 
			  int *second_size)
{
	eBootBlock_t firstBlock;
	int ret;

	ret = read(fd, &firstBlock, sizeof(firstBlock));
	if (ret != sizeof(firstBlock))
		return EEMILE_CANNOT_READ_FIRST;

	if ( strncmp( (char*)firstBlock.boot_block_header.SysName+1,
		      "Mac Bootloader", 14) == 0 )
	{
		u_int16_t vref = firstBlock.second_param_block.ioVRefNum;
		u_int32_t pos_offset = firstBlock.second_param_block.ioPosOffset;
		u_int32_t req_count = firstBlock.second_param_block.ioReqCount;

		*drive_num = read_short(&vref);
		*second_offset = read_long(&pos_offset);
		*second_size = read_long(&req_count);
	}
	else
		return EEMILE_UNKNOWN_FIRST;

	return 0;
}
