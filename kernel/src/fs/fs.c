#include "common.h"
#include "string.h"

#define min(a,b) ((a) < (b) ? (a) : (b))

typedef struct
{
	char *name;
	uint32_t size;
	uint32_t disk_offset;
} file_info;

typedef struct
{
	bool used;
	uint32_t index;
	uint32_t offset;
} Fstate;

enum
{
	SEEK_SET,
	SEEK_CUR,
	SEEK_END
};

static const file_info file_table[] = {
	{"1.rpg", 188864, 1048576}, {"2.rpg", 188864, 1237440}, {"3.rpg", 188864, 1426304}, {"4.rpg", 188864, 1615168}, {"5.rpg", 188864, 1804032}, {"abc.mkf", 1022564, 1992896}, {"ball.mkf", 134704, 3015460}, {"data.mkf", 66418, 3150164}, {"desc.dat", 16027, 3216582}, {"fbp.mkf", 1128064, 3232609}, {"fire.mkf", 834728, 4360673}, {"f.mkf", 186966, 5195401}, {"gop.mkf", 11530322, 5382367}, /*{"map.mkf", 1496578, 16912689}, {"mgo.mkf", 1577442, 18409267}, {"m.msg", 188232, 19986709},*/{"m.msg", 188232, 16912689}, {"map.mkf", 1496578, 17100921}, {"mgo.mkf", 1577442, 18597499}, {"mus.mkf", 331284, 20174941}, {"pat.mkf", 8488, 20506225}, {"rgm.mkf", 453202, 20514713}, {"rng.mkf", 4546074, 20967915}, {"sss.mkf", 557004, 25513989}, {"voc.mkf", 1997044, 26070993}, {"wor16.asc", 5374, 28068037}, {"wor16.fon", 82306, 28073411}, {"word.dat", 5650, 28155717}, {"credits_bgm.wav", 6631340, /*1048576*/28161367},
};

#define NR_FILES (sizeof(file_table) / sizeof(file_table[0]))

Fstate files[NR_FILES + 3];

void ide_read(uint8_t *, uint32_t, uint32_t);
void ide_write(uint8_t *, uint32_t, uint32_t);

/* Please implement a simple file system here */

int fs_open(const char *pathname, int flags)
{
	// panic("Please implement fs_open at fs.c");
	for(int i = 0; i < NR_FILES; i++) {
	    if(strcmp(pathname, file_table[i].name) == 0) {
	        for (int fd = 3; fd < NR_FILES + 3; fd++)
	            if(!files[fd].used) {
	                files[fd].used = true;
        	        files[fd].index = i;
        	        files[fd].offset = 0;
        	        return fd;
	            }
	    }
	}
	assert(0);
	return -1;
}


size_t fs_read(int fd, void *buf, size_t len)
{
	assert(fd > 2 && fd < NR_FILES + 3);
	// panic("Please implement fs_read at fs.c");
	if(!len || files[fd].offset >= file_table[files[fd].index].size) {
	     Log("[fs_read] name=%s fd=%d off=%u len=0 -> buf=%p (skip)\n",
      file_table[files[fd].index].name, fd, (unsigned)files[fd].offset, buf);
	    return 0;
	}
	len = min(len, file_table[files[fd].index].size - files[fd].offset);
	/*Log(
      "[fs_read] name=%s fd=%d off=%u len=%u -> buf=%p\n",
      file_table[fd-3].name, fd,
      (unsigned)files[fd].offset, (unsigned)len, buf);*/
	ide_read(buf, file_table[files[fd].index].disk_offset + files[fd].offset, len);
	files[fd].offset += len;
	return len;
}

size_t fs_write(int fd, void *buf, size_t len)
{
	assert(fd <= 2);
#ifdef HAS_DEVICE_SERIAL
	int i;
	extern void serial_printc(char);
	for (i = 0; i < len; i++)
	{
		serial_printc(((char *)buf)[i]);
	}
#else
	asm volatile(".byte 0x82"
				 : "=a"(len)
				 : "a"(4), "b"(fd), "c"(buf), "d"(len));
#endif

	return len;
}

off_t fs_lseek(int fd, off_t offset, int whence)
{
    assert(fd > 2 && fd < NR_FILES + 3);
	// panic("Please implement fs_lseek at fs.c");
	switch(whence) {
	    case SEEK_SET: {
	        assert(offset >= 0 && offset <= file_table[files[fd].index].size);
	        files[fd].offset = min(file_table[files[fd].index].size, (size_t)offset);
	        return files[fd].offset;
	    }
	    case SEEK_CUR: {
	        off_t tmp = (off_t)files[fd].offset + offset;
	        assert(tmp >= 0 && tmp <= file_table[files[fd].index].size);
	        files[fd].offset = min(file_table[files[fd].index].size, (size_t)tmp);
	        return files[fd].offset;
	    }
	    case SEEK_END: {
	        off_t tmp = (off_t)file_table[files[fd].index].size + offset;
	        assert(tmp >= 0 && tmp <= file_table[files[fd].index].size);
	        files[fd].offset = min(file_table[files[fd].index].size, (size_t)tmp);
	        return files[fd].offset;
	    }
	}
	assert(0);
	return -1;
}

int fs_close(int fd)
{
	// panic("Please implement fs_close at fs.c");
	assert(fd > 2 && fd < NR_FILES + 3);
	files[fd].used = false; // 难道不应该有个counter吗
	files[fd].index = 0;
	files[fd].offset = 0;
	return 0;
}
