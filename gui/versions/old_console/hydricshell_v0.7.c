#include "lib/vga.h"
#include "lib/console.h"
#include "lib/types.h"
#include "lib/system.h"
#include "lib/api.h"

/* COLORS
0x0 Black
0x1 Blue
0x2 Green
0x3 Cyan
0x4 Red
0x5 Magenta
0x6 Brown
0x7 Light Grey
0x8 Dark Grey
0x9 Light Blue
0xA Light Green
0xB Light Cyan
0xC Light Red
0xD Light Magenta
0xE Yellow
0xF White
*/

extern volatile int line_done;
extern volatile u8 char_done;

const char *input = NULL;
extern char *prompt;
extern int prompt_len;
extern char cmd_history[20][256];
extern int cmd_history_count;
extern int cmd_history_i;

void hydricshell_run(hDir hydfs[MAX_HDIRS], u8 disk_buffer[HFILE_MAX_SIZE], u8 disk_bufferc[HFILE_MAX_SIZE])
{
	prompt_len = kstrlen(default_prompt);

	API console = {
		.putc = kputc,
		.puti = kputi,
		.print = kprint,
		.print_color = kprint_color,
		.print_2 = kprint_2,
		.clear = kclear,
		.clear_line = kclear_line,
		.clear_buffer = kclear_buffer,
		.mvcursor = kmvcursor,
		.get_buffer = kget_buffer,
		.getc = kgetc,
		.strcmp = kstrcmp,
		.strncmp = kstrncmp,
		.strcpy = kstrcpy,
		.strcat = kstrcat,
		.strlen = kstrlen,
		.setprompt = ksetprompt,
		.line_done = &line_done,
		.char_done = &char_done,
		.get_input = kget_input,
		.setcolor = ksetcolor,
		.combine_color = kcombine_color
	};

	Colors color_index[16] = {
		{'0', 0x0}, {'1', 0x1}, {'2', 0x2}, {'3', 0x3},
		{'4', 0x4}, {'5', 0x5}, {'6', 0x6}, {'7', 0x7},
		{'8', 0x8}, {'9', 0x9}, {'A', 0xA}, {'B', 0xB},
		{'C', 0xC}, {'D', 0xD}, {'E', 0xE}, {'F', 0xF}
	};
	kprint_color("\nHydricShell loaded!\n\n", 0x03); // HydricShell is the shell and HydricCore is the kernel (names
	kprint_color("Welcome to HydricOS! Type 'help' to get started.\n\n", 0x0B);
	kprint_color("WARNING: ", 0x0C); kprint_color("if you switch to a new disk, make sure to run 'full_format' before\nusing it.\n", 0x0F);
	ksetprompt(prompt);

	while(1)
	{
		if(line_done) {
			line_done = 0;
			input = kget_buffer();
			if(cmd_history_count > 19) {
				for(int i = 1; i < 19; i++)
					kstrcpy(cmd_history[i-1], cmd_history[i]);
				cmd_history_count = 19;}
			kstrcpy(cmd_history[cmd_history_count++], input);
			cmd_history_i = cmd_history_count;
			
			if(kstrcmp(input, "echo") == 0 || kstrcmp(input, "echo ") == 0) {
				if(kcolor == default_color)
					kprint_color("Usage:", 0x0C);
				else kprint("Usage:");
				kprint(" echo <text>\n");
			}
			else if(kstrncmp(input, "echo ", 5) == 0) {
				kprint_2(input + 5, "\n");
			}
			else if(kstrcmp(input, "color") == 0 || kstrcmp(input, "color ") == 0) {
				bad_color:
					if(kcolor == default_color)
						kprint_color("Usage:", 0x0C);
					else kprint("Usage:");
					kprint(" color <BgFg> ('color help' for detailed usage)\n");
			}
			else if(kstrncmp(input, "color ", 6) == 0) {
		        if(kstrcmp(input + 6, "help") == 0) {
					kprint_color("0 = Black       ", 0x0F); kprint_color("1 = Blue            ", 0x01);
					kprint_color("2 = Green", 0x02); kprint_color("         3 = Cyan      \n", 0x03);
					kprint_color("4 = Red         ", 0x04); kprint_color("5 = Magenta         ", 0x05);
					kprint_color("6 = Brown         ", 0x06); kprint_color("7 = Light Grey\n", 0x07);
					kprint_color("8 = Dark Grey   ", 0x08); kprint_color("9 = Light Blue      ", 0x09);
					kprint_color("A = Light Green   ", 0x0A); kprint_color("B = Light Cyan\n", 0x0B);
					kprint_color("C = Light Red   ", 0x0C); kprint_color("D = Light Magenta   ", 0x0D);
					kprint_color("E = Yellow        ", 0x0E); kprint_color("F = White     \n", 0x0F);
					kprint("Example: 'color F1' will make BLUE text on WHITE background.        \n");
					kprint_2("The default color is ", default_color_str);
					kputc('\n');
				}
				else {
					vga_color bg_color;
					vga_color fg_color;
					int bg_found = 0;
					int fg_found = 0;
					if (input[6] == '\0' || input[7] == '\0') {
						goto bad_color;
					}
                    
					for(int i = 0; i < 16; i++) {
						if(input[6] == color_index[i].color) {
							bg_color = color_index[i].color_code;
							bg_found = 1;
							break;}}
					for(int i = 0; i < 16; i++) {
						if(input[7] == color_index[i].color) {
							fg_color = color_index[i].color_code;
							fg_found = 1;
							break;}}
					if(!bg_found || !fg_found) goto bad_color;
					vga_color full_color = kcombine_color(bg_color, fg_color);
					if(bg_color == fg_color) {
						kprint_color("Warning: ", 0x0E);
						kprint_color("foreground and background are the same color, text will be invisible.\n", 0x0F);}
					ksetcolor(full_color);
				}
			}
			else if(kstrcmp(input, "fwrite") == 0 ||
					kstrcmp(input, "fwrite ") == 0) {
				bad_fwrite:
					if(kcolor == default_color)
						kprint_color("Usage:", 0x0C);
					else kprint("Usage:");
					kprint(" fwrite <filename> <text>\n");
			}
			else if(kstrncmp(input, "fwrite", kstrlen("fwrite")) == 0) {
				char filenamebuf[MAX_HFILENAME] = {0};
				char textbuf[512] = {0};
				const char *inputc = (const char*)input;
				while(*inputc && *inputc != ' ') inputc++;
				if(!*inputc) goto bad_fwrite;
				inputc++;
				int i = 0;
				
				while(*inputc && *inputc != ' ') {filenamebuf[i] = *inputc; inputc++; i++;}
				if(!*inputc) goto bad_fwrite;
				inputc++;
				filenamebuf[i] = '\0';
				kstrcpy(textbuf, inputc);
				if(!filenamebuf[0] || !textbuf[0]) goto bad_fwrite;
				write_file(hydfs, disk_buffer, filenamebuf, textbuf);
			}
			else if(kstrcmp(input, "fread") == 0 ||
					kstrcmp(input, "fread ") == 0) {
				bad_fread:
					if(kcolor == default_color)
						kprint_color("Usage:", 0x0C);
					else kprint("Usage:");
					kprint(" fread <filename>\n");
			}
			else if(kstrncmp(input, "fread", kstrlen("fread")) == 0) {
				char filename[MAX_HFILENAME] = {0};
				const char *inputc = (const char*)input;
				while(*inputc && *inputc != ' ') inputc++;
				if(!*inputc) goto bad_fread;
				inputc++;
				int i = 0;
				while(*inputc && *inputc != ' ') {filename[i] = *inputc; inputc++; i++;}
				inputc++;
				filename[i] = '\0';
				if(!filename[0]) goto bad_fread;
				if(read_file(hydfs, disk_buffer, filename, 'r') == 0)
					kprint_2(disk_buffer, "\n");
			}
			
			else if(kstrcmp(input, "fappend") == 0 ||
					kstrcmp(input, "fappend ") == 0) {
				bad_fappend:
					if(kcolor == default_color)
						kprint_color("Usage:", 0x0C);
					else kprint("Usage:");
					kprint(" fappend <filename> <text>\n");
			}
			else if(kstrncmp(input, "fappend", kstrlen("fappend")) == 0) {
				char filenamebuf[MAX_HFILENAME] = {0};
				char new_text[512] = {0};
				const char *inputc = input;
				int i = 0;
				
				while(*inputc && *inputc != ' ') inputc++;
				if(!*inputc) goto bad_fappend;
				inputc++;
				while(*inputc && *inputc != ' ') {filenamebuf[i] = *inputc; inputc++; i++;}
				if(!*inputc) goto bad_fappend;
				inputc++;
				filenamebuf[i] = '\0';
				kstrcpy(new_text, inputc);
				if(!filenamebuf[0] || !new_text[0]) goto bad_fappend;
				read_file(hydfs, disk_buffer, filenamebuf, 'a');
				char combined[512] = {0};
				kstrcpy(combined, (char*)disk_buffer);
				kstrcat(combined, new_text);
				write_file(hydfs, disk_buffer, filenamebuf, combined);
			}
			
			else if(kstrcmp(input, "fprepend") == 0 ||
					kstrcmp(input, "fprepend ") == 0) {
				bad_fprepend:
					if(kcolor == default_color)
						kprint_color("Usage:", 0x0C);
					else kprint("Usage:");
					kprint(" fprepend <filename> <text>\n");
			}
			else if(kstrncmp(input, "fprepend", kstrlen("fprepend")) == 0) {
				char filenamebuf[MAX_HFILENAME] = {0};
				char new_text[512] = {0};
				const char *inputc = input;
				int i = 0;
				while(*inputc && *inputc != ' ') inputc++;
				if(!*inputc) goto bad_fprepend;
				inputc++;
				while(*inputc && *inputc != ' ') {filenamebuf[i] = *inputc; inputc++; i++;}
				if(!*inputc) goto bad_fprepend;
				inputc++;
				filenamebuf[i] = '\0';
				kstrcpy(new_text, inputc);
				if(!filenamebuf[0] || !new_text[0]) goto bad_fprepend;
				read_file(hydfs, disk_buffer, filenamebuf, 'p');
				char combined[512] = {0};
				kstrcpy(combined, new_text);
				kstrcat(combined, (char*)disk_buffer);
				write_file(hydfs, disk_buffer, filenamebuf, combined);
			}
			
			else if(kstrcmp(input, "list") == 0 || kstrcmp(input, "list ") == 0) {
				for(int d = 0; d < MAX_HDIRS; d++) {
					if(hydfs[d].is_used == 1) {
						kprint_2(hydfs[d].name, "/\n");
					}
				}
			}
			else if(kstrncmp(input, "list ", 5) == 0) {
				char dir[MAX_HFILENAME] = {0};
				kstrcpy(dir, input + 5);
				u8 found = 0;
				
				for(int d = 0; d < MAX_HDIRS; d++) {
					if(hydfs[d].is_used &&
					kstrcmp(hydfs[d].name, dir) == 0) {
						found = 1;
						kprint("FILENAME"); kmvcursor(32, cursor / 80);
						kprint("START SECTOR\n");
						for(int f = 0; f < MAX_HFILES_PER_HDIR; f++) {
							if(hydfs[d].files[f].is_used) {
								kprint(hydfs[d].files[f].name);
								kmvcursor(32, cursor / 80);
								kputi(hydfs[d].files[f].start_sector);
								kprint("\n");
							}
						}
						break;
					}
				}
				if(!found) {
					if(kcolor == default_color)
						kprint_color("Error:", 0x0C);
					else kprint("Error:");
					kprint_2(" no such directory: '", dir); kprint("'\n");}
			}
			else if(kstrcmp(input, "del") == 0 || kstrcmp(input, "del ") == 0) {
				bad_del:
					if(kcolor == default_color)
						kprint_color("Usage:", 0x0C);
					else kprint("Usage:");
					kprint(" del <filename>\n");
			}
			else if(kstrncmp(input, "del ", 4) == 0) {
				char filename[MAX_HFILENAME] = {0};
				char dir[MAX_HFILENAME] = {0};
				char file[MAX_HFILENAME] = {0};
				kstrcpy(filename, input + 4);
				filename_to_dir_file(filename, dir, file);
				if(!filename[0]) goto bad_del;
				
				u8 deleted = 0;
				u8 found = 0;
				for(int d = 0; d < MAX_HDIRS; d++) {
					if(hydfs[d].is_used == 1 &&
					kstrcmp(hydfs[d].name, dir) == 0) {
						found = 1;
						for(int f = 0; f < MAX_HFILES_PER_HDIR; f++) {
							if(hydfs[d].files[f].is_used == 1 &&
							kstrcmp(hydfs[d].files[f].name, file) == 0) {
								hydfs[d].files[f].is_used = 0;
								kprint_2("Deleted ", filename); kputc('\n');
								save_table(hydfs);
								deleted = 1;
								break;
							}
						}
					}
					if(deleted) break;
				}
				
				if(!found) {
					if(kcolor == default_color)
						kprint_color("Error: ", 0x0C);
					else kprint("Error: ");
					kprint_2(" no such directory: '", dir);
					kprint("'\n");
				}
				
				if(found && !deleted) {
					if(kcolor == default_color)
						kprint_color("Error: ", 0x0C);
					else kprint("Error: ");
					kprint_2("'", file);
					kprint_2("' does not exist in ", dir);
					kprint("/\n");
				}
			}
			else if(kstrcmp(input, "move") == 0 ||
				kstrcmp(input, "move ") == 0) {
				bad_move:
					if(kcolor == default_color)
						kprint_color("Usage:", 0x0C);
					else kprint("Usage:");
					kprint(" move <filename> <new_filename>\n");
			}
			else if(kstrncmp(input, "move ", kstrlen("move ")) == 0) {
				char filename[MAX_HFILENAME] = {0};
				char dir[MAX_HFILENAME] = {0};
				char file[MAX_HFILENAME] = {0};
				char new_filename[MAX_HFILENAME] = {0};
				char new_dir[MAX_HFILENAME] = {0};
				char new_file[MAX_HFILENAME] = {0};
				
				const char *inputc = input;
				while(*inputc && *inputc != ' ') inputc++;
				if(!*inputc) goto bad_move;
				inputc++;
				int i = 0;
				while(*inputc && *inputc != ' ') {filename[i] = *inputc; inputc++; i++;}
				inputc++;
				filename[i] = '\0';
				if(!filename[0] || !*inputc) goto bad_move;
				kstrcpy(new_filename, inputc);
				
				filename_to_dir_file(filename, dir, file);
				filename_to_dir_file(new_filename, new_dir, new_file);
				
				u8 deleted = 0;
				u8 found = 0;
				for(int d = 0; d < MAX_HDIRS; d++) {
					if(hydfs[d].is_used == 1 &&
					kstrcmp(hydfs[d].name, dir) == 0) {
						found = 1;
						for(int f = 0; f < MAX_HFILES_PER_HDIR; f++) {
							if(hydfs[d].files[f].is_used == 1 &&
							kstrcmp(hydfs[d].files[f].name, file) == 0) {
								read_file(hydfs, disk_buffer, filename, 'n');
								hydfs[d].files[f].is_used = 0;
								deleted = 1;
								break;
							}
						}
					}
					if(deleted) break;
				}
				
				if(!found) {
					if(kcolor == default_color)
						kprint_color("Error: ", 0x0C);
					else kprint("Error: ");
					kprint_2(" no such source directory: '", dir);
					kprint("'\n");
				}
				else if(found && !deleted) {
					if(kcolor == default_color)
						kprint_color("Error: ", 0x0C);
					else kprint("Error: ");
					kprint_2("Source file '", file);
					kprint_2("' does not exist in ", dir);
					kprint("/\n");
				}
				else if(found && deleted) {
					kstrcpy((char*)disk_bufferc, (char*)disk_buffer);
					write_file(hydfs, disk_buffer, new_filename, disk_bufferc);
					//save_table(hydfs);
				}
			}
			
			else if(kstrcmp(input, "mkdir") == 0 ||
			kstrcmp(input, "mkdir ") == 0) {
				bad_mkdir:
					if(kcolor == default_color)
						kprint_color("Usage:", 0x0C);
					else kprint("Usage:");
					kprint(" mkdir <dirname>\n");
			}
			else if(kstrncmp(input, "mkdir ", kstrlen("mkdir ")) == 0) {
				char dir[MAX_HFILENAME] = {0};
				int slot = -2;
				kstrcpy(dir, input + kstrlen("mkdir "));
				if(!dir[0]) goto bad_mkdir;
				for(int d = 0; d < MAX_HDIRS; d++) {
					if(hydfs[d].is_used == 1 &&
					kstrcmp(hydfs[d].name, dir) == 0) {
						kprint("Directory already exists.\n");
						slot = -1;
						break;}
					else if(hydfs[d].is_used == 0 &&
					kstrcmp(hydfs[d].name, dir) != 0) {
						slot = d;
						break;
					}
				}
				if(slot == -2) kprint("No space left for new directories.\n");
				else if(slot != -1 && slot != -2){
					kstrcpy(hydfs[slot].name, dir);
					hydfs[slot].is_used = 1;
					hydfs[slot].removable = 1;
					kprint_2("Created '", dir); kprint("/'.\n");
					save_table(hydfs);
				}
			}
			else if(kstrcmp(input, "deldir") == 0 ||
			kstrcmp(input, "deldir ") == 0) {
				bad_deldir:
					if(kcolor == default_color)
						kprint_color("Usage:", 0x0C);
					else kprint("Usage:");
					kprint(" deldir <dirname>\n");
			}
			else if(kstrncmp(input, "deldir ", kstrlen("deldir ")) == 0) {
				char dir[MAX_HFILENAME] = {0};
				int slot = -1;
				kstrcpy(dir, input + kstrlen("deldir "));
				if(!dir[0]) goto bad_deldir;
				for(int d = 0; d < MAX_HDIRS; d++) {
					if(hydfs[d].is_used == 1 &&
					kstrcmp(hydfs[d].name, dir) == 0) {
						slot = d;
						break;
					}
				}
				if(slot == -1) {if(kcolor == default_color)
					kprint_color("Error:", 0x0C);
					else kprint("Error:");
					kprint_2(" target directory '", dir);
					kprint("/' does not exist.\n");
				}
				else if(slot != -1) {
					if(hydfs[slot].removable == 0) {
						kputc('\'');
						kprint_2(dir, "/' is a non-removable directory.\n");
					}
					else {
						kprint_color("WARNING:", 0x0C); kprint_2(" any data in '", dir);
						kprint("/' will be marked as "); kprint_color("empty space", 0x0C);
						kprint(".\nAre you "); kprint_color("sure", 0x0C); kprint(" you want to continue?\n");
						const char *choice = kget_input("[y/n]: ");
						if(kstrncmp(choice, "y", 1) == 0 || kstrncmp(choice, "Y", 1) == 0) {
							for(int f = 0; f < MAX_HFILES_PER_HDIR; f++)
								hydfs[slot].files[f].is_used = 0;
							hydfs[slot].is_used = 0;
							save_table(hydfs);
							kprint_2("Deleted '", dir); kprint("'.\n");
						}
						else kprint("Aborting: no changes were made to the disk.\n");
					}
				}
			}
			else if(kstrcmp(input, "rendir") == 0 ||
			kstrcmp(input, "rendir ") == 0) {
				bad_rndir:
					if(kcolor == default_color)
						kprint_color("Usage:", 0x0C);
					else kprint("Usage:");
					kprint(" rendir <dirname> <new_dirname>\n");
			}
			else if(kstrncmp(input, "rendir ", kstrlen("rendir ")) == 0) {
				char dir[MAX_HFILENAME] = {0};
				char new_dir[MAX_HFILENAME] = {0};
				int slot = -1;
				
				const char *inputc = (const char*)input;
				while(*inputc && *inputc != ' ') inputc++;
				if(!*inputc) goto bad_rndir;
				inputc++;
				int i = 0;
				while(*inputc && *inputc != ' ') {
					dir[i] = *inputc; inputc++; i++;}
				inputc++;
				dir[i] = '\0';
				if(!dir[0] || !*inputc) goto bad_rndir;
				kstrcpy(new_dir, inputc);
				if(!dir[0] || !new_dir[0]) goto bad_rndir;
				
				for(int d = 0; d < MAX_HDIRS; d++) {
					if(hydfs[d].is_used == 1 &&
					kstrcmp(hydfs[d].name, dir) == 0) {
						slot = d;
						break;
					}
				}
				if(slot == -1) {if(kcolor == default_color)
					kprint_color("Error:", 0x0C);
					else kprint("Error:");
					kprint_2(" target directory '", dir);
					kprint("' does not exist.\n");
				}
				else if(slot != -1) {
					if(hydfs[slot].removable == 0)
						kprint_2(dir, " is a non-renamable directory.\n");
					else {
						kstrcpy(hydfs[slot].name, new_dir);
						save_table(hydfs);
						kprint_2("Renamed '", dir);
						kprint_2("/' to '", new_dir);
						kprint("/'.\n");
					}
				}
			}			
			
			else if(kstrcmp(input, "format_disk") == 0) {
				kprint_color("WARNING:", 0x0C); kprint(" any user data (except 'usrbin/' and 'sysbin/') will be marked as "); kprint_color("empty space", 0x0C);
				kprint(".\nAre you "); kprint_color("sure", 0x0C); kprint(" you want to continue?\n");
				const char *choice = kget_input("[y/n]: ");
				if(kstrncmp(choice, "y", 1) == 0 || kstrncmp(choice, "Y", 1) == 0)
					{format_disk(hydfs, disk_buffer); kprint("Formatted the disk.\n");}
				else kprint("No changes were made to the disk. Aborting.\n");
			}
			else if(kstrcmp(input, "full_format") == 0) {
				kprint_color("WARNING:", 0x0C); kprint(" any user data (INCLUDING contents of 'usrbin/' and 'sysbin/') will be\nmarked as "); kprint_color("empty space", 0x0C);
				kprint(".\nAre you "); kprint_color("sure", 0x0C); kprint(" you want to continue?\n");
				const char *choice = kget_input("[y/n]: ");
				if(kstrncmp(choice, "y", 1) == 0 || kstrncmp(choice, "Y", 1) == 0)
					{full_format_disk(hydfs, disk_buffer); kprint("Formatted the disk.\n");}
				else kprint("No changes were made to the disk. Aborting.\n");
			}
			else if(kstrcmp(input, "sysinfo") == 0) {
				kprint_color("HydricOS by Ewolyou\n", 0x03);
				kprint_color("   (", 0x0B); kprint_color("  ", 0xB0); kprint_color(")      ", 0x0B); //   (  ) HydricOS
				kprint_color("OS: HydricOS v0.7\n", default_color);
				kprint_color("  (", 0x0B); kprint_color("    ", 0xB0); kprint_color(")     ", 0x0B); //  (    ) HydricCore
				kprint_color("Kernel: HydricCore v0.3\n", default_color);
				kprint_color(" (", 0x0B); kprint_color("      ", 0xB0); kprint_color(")    ", 0x0B); // (      ) HydricShell
				kprint_color("Shell: HydricShell v0.7\n", default_color);
				kprint_color("(", 0x0B); kprint_color("        ", 0xB0); kprint_color(")   ", 0x0B); //(        ) Terminal
				kprint_color("Terminal: VGA Text Mode\n", default_color);
				kprint_color("(", 0x0B); kprint_color("        ", 0xB0); kprint_color(")   ", 0x0B); //(        ) Terminal Font
				kprint_color("Terminal Font: IBM Code Page 437\n", default_color);
				kprint_color(" (", 0x0B); kprint_color("      ", 0xB0); kprint_color(")    ", 0x0B); // (      ) DE
				kprint_color("DE: N/A\n", default_color); // DE planned to be HydroVision
				kprint_color("             ", 0x0B); kprint_color("   ", 0x00);                      // COLORS 1
				kprint_color("   ", 0x10); kprint_color("   ", 0x20); kprint_color("   ", 0x30); kprint_color("   ", 0x40); kprint_color("   ", 0x50);
				kprint_color("   ", 0x60); kprint_color("   \n", 0x70);
				kprint_color("             ", 0x0B); kprint_color("   ", 0x80);                      // COLORS 2
				kprint_color("   ", 0x90); kprint_color("   ", 0xA0); kprint_color("   ", 0xB0); kprint_color("   ", 0xC0); kprint_color("   ", 0xD0);
				kprint_color("   ", 0xE0); kprint_color("   \n", 0xF0);
			}
			else if(kstrcmp(input, "clear") == 0) kclear();
			else if(kstrcmp(input, "help") == 0) {
				kprint("Implicit commands:\n");
				kprint("echo <text>                      prints text back to the terminal.\n");
				kprint("fwrite <filename> <text>         writes to files (overwrite).\n");
				kprint("fappend <filename> <text>        appends to files.\n");
				kprint("fprepend <filename> <text>       prepends to files.\n");
				kprint("fread <filename>                 prints a file's contents to the terminal.\n");
				kprint("del <filename>                   deletes a file (marks as empty).\n");
				kprint("move <filename> <new_filename>   moves/renames a file.\n");
				kprint("mkdir <dirname>                  creates a new directory.\n");
				kprint("deldir <dirname>                 recursively deletes a directory (marks empty).\n");
				kprint("rendir <dirname> <new_dirname>   renames a directory.\n");
				kprint("list <optional: directory>       lists all directories/files.\n");
				kprint("format_disk                      formats all user data (except usrbin & sysbin).");
				kprint("full_format                      also formats usrbin and sysbin (dirs stay).\n");
				kprint("color <BgFg>                     changes the terminal color.\n");
				kprint("sysinfo                          shows system info and logo.\n");
				kprint("clear                            clears the screen with current color.\n");
				kprint("reboot                           restarts the machine.\n");
				kprint("halt                             stops the CPU for safe power off.\n");
				kprint("help                             shows this menu.\n");
				kprint("You can type a file's name (in usrbin/ or sysbin/) to execute an injected binary");
			}
			else if(kstrcmp(input, "halt") == 0) {
				kprint_color("\nThe system is now safe to power down.\n\n", 0x0F);
				halt_cpu();}
			else if(kstrcmp(input, "reboot") == 0) reboot();
			else {
				u8 *mem = (u8*)0x200000;
				const char *inputc = input;
				char cmd_name[MAX_HFILENAME] = {0};
				int i = 0;
				while(*inputc && *inputc != ' ' &&
					*inputc != '\0' && i < MAX_HFILENAME) {cmd_name[i] = *inputc; i++; inputc++;}
				cmd_name[i] = '\0';
				for(int j = 0; j < i; j++) inputc--;
				i = 0;
				char filename[MAX_HFILENAME] = {0};
				char filename2[MAX_HFILENAME] = {0};
				kstrcpy(filename, "usrbin/");
				kstrcat(filename, cmd_name);
				kstrcpy(filename2, "sysbin/");
				kstrcat(filename2, cmd_name);
				int cmd_found = 1;
				if(read_file(hydfs, disk_buffer, filename, 'x') != 0)
					if(read_file(hydfs, disk_buffer, filename2, 'x') != 0) {
						cmd_found = 0;
						kprint_2("HydricShell: '", cmd_name); kprint("': command not found\n");
					}
				if(cmd_found) {
					for(size_t i = 0; i < HFILE_MAX_SIZE; i++)
						mem[i] = disk_buffer[i];
					((void (*)(API*))mem)(&console);
				}
				for(int j = 0; j < MAX_HFILENAME; j++) cmd_name[j] = 0;
			}
			ksetprompt(prompt);
			kclear_buffer();
		}
	}
}
