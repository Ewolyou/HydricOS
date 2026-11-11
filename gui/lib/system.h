#ifndef SYSTEM_H
#define SYSTEM_H

#define HFILE_MAX_SIZE 51200
#define MAX_HFILES 320
#define MAX_HFILENAME 32

#define MAX_HDIRS 10
#define MAX_HFILES_PER_HDIR 32

#define HYDFS_TABLE_START 100
#define HYDFS_DATA_START 127

typedef struct __attribute__((packed)) {
	size_t start_sector;
	size_t size;
	u8 is_used;
	u8 executable;
	char name[MAX_HFILENAME];
} hFile;

typedef struct __attribute__((packed)) {
	char name[MAX_HFILENAME];
	u8 removable;
	u8 is_used;
	hFile files[MAX_HFILES_PER_HDIR];
	u8 padding[5];
} hDir;

void halt_cpu(void);
void reboot(void);
void ata_read_sector(u32 lba, u8 *buffer);
void ata_write_sector(u32 lba, u8 *buffer);
void save_table(hDir table[MAX_HDIRS]);
void read_table(hDir table[MAX_HDIRS]);
void format_disk(hDir table[MAX_HDIRS], u8 *buffer);
void full_format_disk(hDir table[MAX_HDIRS], u8 *buffer);
void write_file(hDir table[MAX_HDIRS], u8 *buffer, const char *filename, const char *text);
int read_file(hDir table[MAX_HDIRS], u8 *buffer, const char *filename, const char type);
int file_exists(hDir table[MAX_HDIRS], const char *filename);
int filename_to_dir_file(const char *filename, char dir[MAX_HFILENAME], char file[MAX_HFILENAME]);

#endif




// "why??" you would ask... why not?
