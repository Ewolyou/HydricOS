#include "types.h"
#include "system.h"
#include "console.h"
#include "gui.h"

extern BootInfo *info;

static inline void outb(u16 port, u8 val)
{
	__asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline u8 inb(u16 port)
{
	u8 ret;
	__asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
	return ret;
}

void halt_cpu(void) {
	__asm__ volatile ("cli");
	while(1) {
		__asm__ volatile ("hlt");}
}

void reboot(void) {
	outb(0x64, 0xFE);
	while(1) {}
}

static void wait_for_drive(void) {
	for(int i=0;i<4;i++) inb(0x3F6);
	while((inb(0x1F7) & 0x80) || (!(inb(0x1F7) & 0x08)));
}

static void nonbusy_drive_and_registers(u32 lba) {
	// we dont want a busy driveeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee
	while(inb(0x1F7) & 0x80);

	// register
	outb(0x1F6, 0xE0 | ((lba >> 24) & 0x0F)); // "here!"
	outb(0x1F2, 1);                      // sector count, "HERE!"
	outb(0x1F3, (unsigned char)lba);       // low, "HEEHEHEHEHEHERRREEEE!!!!"
	outb(0x1F4, (unsigned char)(lba >> 8));   // mid
	outb(0x1F5, (unsigned char)(lba >> 16));  // high
}

void ata_read_sector(u32 lba, u8 *buffer) {
	nonbusy_drive_and_registers(lba);
    // finally read
	outb(0x1F7, 0x20); 
    
	// wait wait wait wait wait wait wait wait wait wait wait wait wait wait wait wait
	wait_for_drive();
	__asm__ volatile (
			"push %%es\n\t"
			"mov %%ds, %%ax\n\t"
			"mov %%ax, %%es\n\t"
			"push %%edi\n\t"
			"cld\n\t"
			"rep insw\n\t"
			"pop %%edi\n\t"
			"pop %%es"
			: "+D"(buffer)
			: "d"(0x1F0), "c"(256)
			: "memory", "eax"
		);
}

void ata_write_sector(u32 lba, u8 *buffer) {
	__asm__ volatile ("cli");
	nonbusy_drive_and_registers(lba);
	
	outb(0x1F7, 0x30);
	
	for(int i = 0; i < 4; i++) inb(0x3F6);

	volatile u8 status;
	do {status = inb(0x1F7);
		} while ((status & 0x80) || !(status & 0x08));

	__asm__ volatile (
		"cld\n\t"
		"rep outsw"
		:
		: "S"(buffer), "d"(0x1F0), "c"(256)
		: "memory", "eax"
	);

	do {status = inb(0x1F7);} while (status & 0x80);

	__asm__ volatile ("sti");
	
							//bsy thing
							/*while(inb(0x1F7) & 
							while(inb(0x1F7) & 0x80);
							__asm__ volatile ("sti");
						}0x80);
							//flush just like fflush() but we dont have that here and this is not a FILE*
							outb(0x1F7, 0xE7);*/
}

void save_table(hDir table[MAX_HDIRS]) {
	u8 *raw = (u8*)table;
	for(int i = HYDFS_TABLE_START; i < HYDFS_DATA_START; i++)
		ata_write_sector(i,
			raw + (512 * (i - HYDFS_TABLE_START)));
}

void read_table(hDir table[MAX_HDIRS]) {
	u8 *raw = (u8*)table;
	for(int i = HYDFS_TABLE_START; i < HYDFS_DATA_START; i++)
		ata_read_sector(i,
			raw + (512 * (i - HYDFS_TABLE_START)));
}

void format_disk(hDir table[MAX_HDIRS], u8 *buffer) {
	for(int i = 0; i < HFILE_MAX_SIZE; i++)
		buffer[i] = 0;

	for(int d = 0; d < MAX_HDIRS; d++) {
		if((kstrcmp(table[d].name, "sysbin") != 0) ||
		(kstrcmp(table[d].name, "usrbin") != 0) ||
		(kstrcmp(table[d].name, "system") != 0))
			for(int f = 0; f < MAX_HFILES_PER_HDIR; f++) {
				table[d].files[f].is_used = 0;
				table[d].files[f].start_sector = 0;
				table[d].files[f].executable = 0;
			}
		table[d].is_used = 0;
		table[d].removable = 1;
		table[d].name[0] = '\0';
	}
	
	kstrcpy(table[0].name, "sysbin");
	table[0].is_used = 1;
	table[0].removable = 0;
	
	kstrcpy(table[1].name, "usrbin");
	table[1].is_used = 1;
	table[1].removable = 0;
	
	kstrcpy(table[2].name, "system");
	table[2].is_used = 1;
	table[2].removable = 0;
	
	char empty[512] = {0};
	for(int i = HYDFS_TABLE_START; i < HYDFS_DATA_START; i++)
		ata_write_sector(i, empty);

    save_table(table);
}

void full_format_disk(hDir table[MAX_HDIRS], u8 *buffer) {
	for(int i = 0; i < HFILE_MAX_SIZE; i++)
		buffer[i] = 0;

	for(int d = 0; d < MAX_HDIRS; d++) {
		for(int f = 0; f < MAX_HFILES_PER_HDIR; f++) {
			table[d].files[f].is_used = 0;
			table[d].files[f].start_sector = 0;
			table[d].files[f].executable = 0;
		}
		table[d].is_used = 0;
		table[d].removable = 1;
		table[d].name[0] = '\0';
	}
	
	kstrcpy(table[0].name, "sysbin");
	table[0].is_used = 1;
	table[0].removable = 0;
	
	kstrcpy(table[1].name, "usrbin");
	table[1].is_used = 1;
	table[1].removable = 0;
	
	kstrcpy(table[2].name, "system");
	table[2].is_used = 1;
	table[2].removable = 0;
	
	char empty[512] = {0};
	for(int i = HYDFS_TABLE_START; i < HYDFS_DATA_START; i++)
		ata_write_sector(i, empty);

    save_table(table);
}

int filename_to_dir_file(const char *filename, char dir[MAX_HFILENAME], char file[MAX_HFILENAME])
{
	int i = 0;
	while(*filename && *filename != '/') {
		dir[i] = *filename; filename++; i++;
	}
	dir[i] = '\0';

	if(*filename != '/') {
		file[0] = '\0';
		return 1;
	}

	filename++;
	kstrcpy(file, filename);
	return 0;
}

void write_file(hDir table[MAX_HDIRS], u8 *disk_buffer, const char *filename, const char *text)
{
	int slot = -2;
	int dir_slot = -1;
	char dir[MAX_HFILENAME] = {0};
	char file[MAX_HFILENAME] = {0};
	
	if(filename_to_dir_file(filename, dir, file) != 0) {
		kprint_color("Error:", RED);
		kprint(" filename must be in 'dir/file' format.\n");
		return;
	}

	for(int d = 0; d < MAX_HDIRS; d++) {
		if(table[d].is_used &&
		kstrcmp(table[d].name, dir) == 0) {
			dir_slot = d;
			slot = -1;
			for(int f = 0; f < MAX_HFILES_PER_HDIR; f++) {
				if(table[d].files[f].is_used &&
				kstrcmp(table[d].files[f].name, file) == 0) {
					if(table[d].files[f].executable) slot = -5;
					else slot = f;
					break;
				}
			}
			break;
		}
		if(slot != -1 && slot != -2) break;
	}

	if(slot == -1) {
		for(int f = 0; f < MAX_HFILES_PER_HDIR; f++) {
			if(table[dir_slot].files[f].is_used == 0) {
				slot = f;
				break;
			}
		}
	}
	
	if(slot == -1) {
		kprint_2("No empty space for new files in ", dir); kprint(".\n");
		return;
	}
	else if(slot == -2) {
		kprint_2("No such target directory: '", dir); kprint("'\n");
		return;
	}
	else if(slot == -5) {
		kprint_2(filename, " is an executable.\n");
		return;
	}
	
	u32 sectors_per_file = HFILE_MAX_SIZE / 512;
	u32 start_sector = HYDFS_DATA_START + (dir_slot * MAX_HFILES_PER_HDIR * sectors_per_file) + (slot * sectors_per_file);
	
	for(size_t i = 0; i < HFILE_MAX_SIZE; i++) disk_buffer[i] = 0;
	for(size_t i = 0; i < HFILE_MAX_SIZE && text[i] != '\0'; i++)
		disk_buffer[i] = text[i];
	
	for(size_t i = 0; i < (HFILE_MAX_SIZE / 512); i++)
		ata_write_sector(start_sector + i,
						 disk_buffer + (i * 512));

	table[dir_slot].files[slot].is_used = 1;
	table[dir_slot].files[slot].executable = 0;
	kstrcpy(table[dir_slot].files[slot].name, file);
	table[dir_slot].files[slot].start_sector = start_sector;
	table[dir_slot].files[slot].size = HFILE_MAX_SIZE;
	
	// save metadata updates back to hydfs
	save_table(table);
	
	kprint_2("Wrote to ", dir);kprint_2("/", file);kputc('\n');
	
	// DEBUG
	//kprint("slot=["); kputint(slot);
	//kprint_2("]\nfilename=[", filename);
	//kprint("]\n");
}

int read_file(hDir table[MAX_HDIRS], u8 *disk_buffer, const char *filename, const char type)
{
	int slot = -1;
	int dir_slot = -1;
	char dir[MAX_HFILENAME] = {0};
	char file[MAX_HFILENAME] = {0};
	
	if(filename_to_dir_file(filename, dir, file) != 0) {
		kprint_color("Error:", RED);
		kprint(" filename must be in 'dir/file' format.\n");
		return 1;
	}
	
	for(int d = 0; d < MAX_HDIRS; d++) {
		if(table[d].is_used &&
		kstrcmp(table[d].name, dir) == 0) {
			dir_slot = d;
			slot = -1;
			for(int f = 0; f < MAX_HFILES_PER_HDIR; f++) {
				if(table[d].files[f].is_used &&
				kstrcmp(table[d].files[f].name, file) == 0) {
					if(table[d].files[f].executable &&
					   type != 'x' && type != 'X') slot = -5;
					else slot = f;
					break;
				}
			}
			break;
		}
		if(slot != -1) break;
	}
	
	if(dir_slot == -1) {
		if(type == 'r' || type == 'R') {
			kprint_color("Error:", RED);
			kprint_2(" no such directory: '", dir); kprint("'.\n");
		}
		return 1;
	}
	
	if(slot == -1) {
		if(type == 'r' || type == 'R') {
			kprint_color("Error:", RED);
			kprint_2(" no such file '", file); kprint_2("' in ", dir); kprint(".\n");
		}
		return 1;
	}
	else if(slot == -5) {
		kprint_2(filename, " is an executable.\n");
		return 2;
	}
	
	u32 sectors_per_file = HFILE_MAX_SIZE / 512;
	u32 start_sector = HYDFS_DATA_START + (dir_slot * MAX_HFILES_PER_HDIR * sectors_per_file) + (slot * sectors_per_file);
	
	for(int i = 0; i < HFILE_MAX_SIZE; i++) disk_buffer[i] = 0;

	for(size_t i = 0; i < (HFILE_MAX_SIZE / 512); i++)
		ata_read_sector(start_sector + i,
						 disk_buffer + (i * 512));
	
	// DEBUG
	//kprint("slot=["); kputint(slot);
	//kprint_2("]\nfilename=[", filename);
	//kprint("]\n");
	
	return 0;
}

int file_exists(hDir table[MAX_HDIRS], const char *filename)
{
	char dir[MAX_HFILENAME] = {0};
	char file[MAX_HFILENAME] = {0};
	if(filename_to_dir_file(filename, dir, file) != 0) return 0;

	for(int d = 0; d < MAX_HDIRS; d++)
		if(kstrcmp(table[d].name, dir) == 0)
			for(int f = 0; f < MAX_HFILES_PER_HDIR; f++)
				if(kstrcmp(table[d].files[f].name, file) == 0)
					return 1;
	return 0;
}


