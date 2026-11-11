#include "lib/gui.h"
#include "lib/console.h"
#include "lib/types.h"
#include "lib/system.h"
#include "lib/api.h"
#include "lib/mouse.h"

extern volatile int line_done;
extern volatile u8 char_done;
extern volatile int cursorx;
extern volatile int cursory;

const char *input = NULL;
extern char *prompt;
extern int prompt_len;
extern char cmd_history[20][256];
extern int cmd_history_count;
extern int cmd_history_i;
extern BootInfo *info;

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
		.setcolor = ksetcolor
	};

	Colors color_index[23] = {
		{'0', BLACK}, {'1', DARK_BLUE}, {'2', DARK_GREEN}, {'3', TEAL},
		{'4', DARK_RED}, {'5', DARK_MAGENTA}, {'6', DARK_YELLOW}, {'7', LIGHT_GRAY},
		{'8', DARK_GRAY}, {'9', BLUE}, {'A', GREEN}, {'B', CYAN},
		{'C', RED}, {'D', MAGENTA}, {'E', YELLOW}, {'F', WHITE},
        {'G', BROWN}, {'H', DARK_PURPLE}, {'I', DARK_PINK}, {'J', GRAY}, {'K', ORANGE}, {'L', PURPLE}, {'M', PINK}
	};

	kprint_color("HydricShell loaded!\n\n", TEAL); // HydricShell is the shell and HydricCore is the kernel (names
	kprint_color("Welcome to HydricOS! Type 'help' to get started.\n\n", CYAN);
	kprint_color("WARNING: ", RED); kprint_color("if you switch to a new disk, make sure to run 'full_format' before using it.\n\n", WHITE);
	ksetprompt(prompt);

	while(1)
	{
		if(line_done) {
			line_done = 0;
			input = kget_buffer();
			if(cmd_history_count > 19) {
				for(int i = 1; i < 20; i++)
					kstrcpy(cmd_history[i-1], cmd_history[i]);
				cmd_history_count = 19;}
			kstrcpy(cmd_history[cmd_history_count++], input);
			cmd_history_i = cmd_history_count;
			
			if(kstrcmp(input, "echo") == 0 || kstrcmp(input, "echo ") == 0) {
				kprint_color("Usage:", RED);
				kprint(" echo <text>\n");
			}
			else if(kstrncmp(input, "echo ", 5) == 0) {
				kprint_2(input + 5, "\n");
			}
			else if(kstrcmp(input, "color") == 0 || kstrcmp(input, "color ") == 0) {
				bad_color:
					kprint_color("Usage:", RED);
					kprint(" color <BgFg> ('color help' for detailed usage)\n");
			}
			else if(kstrncmp(input, "color ", 6) == 0) {
		        if(kstrcmp(input + 6, "help") == 0) {
					kprint_color("0 = Black       ", BLACK); kprint_color("1 = Dark Blue            ", DARK_BLUE);
					kprint_color("2 = Dark Green", DARK_GREEN); kprint_color("         3 = Teal      \n", TEAL);
					kprint_color("4 = Dark Red    ", DARK_RED); kprint_color("5 = Dark Magenta         ", DARK_MAGENTA);
					kprint_color("6 = Dark Yellow        ", DARK_YELLOW); kprint_color("7 = Light Gray\n", LIGHT_GRAY);
					kprint_color("8 = Dark Gray   ", DARK_GRAY); kprint_color("9 = Blue                 ", BLUE);
					kprint_color("A = Green              ", GREEN); kprint_color("B = Cyan\n", CYAN);
					kprint_color("C = Red         ", RED); kprint_color("D = Magenta              ", MAGENTA);
					kprint_color("E = Yellow             ", YELLOW); kprint_color("F = White     \n", WHITE);
                    kprint_color("G = Brown       ", BROWN); kprint_color("H = Dark Purple          ", DARK_PURPLE);
                    kprint_color("I = Dark Pink          ", DARK_PINK); kprint_color("J = Gray     \n", GRAY);
                    kprint_color("K = Orange      ", ORANGE); kprint_color("L = Purple               ", PURPLE);
                    kprint_color("M = Pink\n", PINK);
					kprint("Example: 'color F9' will make BLUE text on WHITE background.        \n");
					kprint_2("The default color is ", default_color_str);
					kputc('\n');
				}
				else {
					u32 bg_color;
					u32 fg_color;
					int bg_found = 0;
					int fg_found = 0;
					if (input[6] == '\0' || input[7] == '\0') {
						goto bad_color;
					}
                    
					for(int i = 0; i < 23; i++) {
						if(input[6] == color_index[i].color) {
							bg_color = color_index[i].color_code;
							bg_found = 1;
							break;}}
					for(int i = 0; i < 23; i++) {
						if(input[7] == color_index[i].color) {
							fg_color = color_index[i].color_code;
							fg_found = 1;
							break;}}
					if(!bg_found || !fg_found) goto bad_color;
					if(bg_color == fg_color) {
						kprint_color("Warning: ", YELLOW);
						kprint_color("foreground and background are the same color, text will be invisible.\n", WHITE);}
					ksetcolor(bg_color, fg_color);
				}
			}
			else if(kstrcmp(input, "fwrite") == 0 ||
					kstrcmp(input, "fwrite ") == 0) {
				bad_fwrite:
					kprint_color("Usage:", RED);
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
					kprint_color("Usage:", RED);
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
					kprint_color("Usage:", RED);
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
					kprint_color("Usage:", RED);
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
						kprint("FILENAME"); kmvcursor(32, cursory);
						kprint("START SECTOR\n");
						for(int f = 0; f < MAX_HFILES_PER_HDIR; f++) {
							if(hydfs[d].files[f].is_used) {
								kprint(hydfs[d].files[f].name);
								kmvcursor(32, cursory);
								kputi(hydfs[d].files[f].start_sector);
								kprint("\n");
							}
						}
						break;
					}
				}
				if(!found) {
					kprint_color("Error:", RED);
					kprint_2(" no such directory: '", dir); kprint("'\n");}
			}
			else if(kstrcmp(input, "del") == 0 || kstrcmp(input, "del ") == 0) {
				bad_del:
					kprint_color("Usage:", RED);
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
					kprint_color("Error: ", RED);
					kprint_2(" no such directory: '", dir);
					kprint("'\n");
				}
				
				if(found && !deleted) {
                    kprint_color("Error: ", RED);
					kprint_2("'", file);
					kprint_2("' does not exist in ", dir);
					kprint("/\n");
				}
			}
			else if(kstrcmp(input, "move") == 0 ||
				kstrcmp(input, "move ") == 0) {
				bad_move:
					kprint_color("Usage:", RED);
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
					kprint_color("Error: ", RED);
					kprint_2(" no such source directory: '", dir);
					kprint("'\n");
				}
				else if(found && !deleted) {
					kprint_color("Error: ", RED);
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
					kprint_color("Usage:", RED);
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
					kprint_color("Usage:", RED);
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
				if(slot == -1) {
					kprint_color("Error:", RED);
					kprint_2(" target directory '", dir);
					kprint("/' does not exist.\n");
				}
				else if(slot != -1) {
					if(hydfs[slot].removable == 0) {
						kputc('\'');
						kprint_2(dir, "/' is a non-removable directory.\n");
					}
					else {
						kprint_color("WARNING:", RED); kprint_2(" any data in '", dir);
						kprint("/' will be marked as "); kprint_color("empty space", RED);
						kprint(".\nAre you "); kprint_color("sure", RED); kprint(" you want to continue?\n");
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
					kprint_color("Usage:", RED);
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
				if(slot == -1) {
					kprint_color("Error:", RED);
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
				kprint_color("WARNING:", RED); kprint(" any user data (except 'usrbin/', 'sysbin/' and 'system/') will be marked as "); kprint_color("empty space", RED);
				kprint(".\nAre you "); kprint_color("sure", RED); kprint(" you want to continue?\n");
				const char *choice = kget_input("[y/n]: ");
				if(kstrncmp(choice, "y", 1) == 0 || kstrncmp(choice, "Y", 1) == 0)
					{format_disk(hydfs, disk_buffer); kprint("Formatted the disk.\n");}
				else kprint("No changes were made to the disk. Aborting.\n");
			}
			else if(kstrcmp(input, "full_format") == 0) {
				kprint_color("WARNING:", RED); kprint(" any user data (INCLUDING contents of 'usrbin/', 'sysbin/' and 'system/') will be marked as "); kprint_color("empty space", RED);
				kprint(".\nAre you "); kprint_color("sure", RED); kprint(" you want to continue?\n");
				const char *choice = kget_input("[y/n]: ");
				if(kstrncmp(choice, "y", 1) == 0 || kstrncmp(choice, "Y", 1) == 0)
					{full_format_disk(hydfs, disk_buffer); kprint("Formatted the disk.\n");}
				else kprint("No changes were made to the disk. Aborting.\n");
			}
			else if(kstrcmp(input, "sysinfo") == 0) {
				kprint_color("HydricOS by Ewolyou\n", TEAL);
				kprint_color("   (", CYAN); draw_rect((cursorx*8), (cursory*8), (8*3), 8, CYAN); kmvcursor(cursorx+3, cursory); kprint_color(")      ", CYAN); //   (  ) HydricOS
				kprint("OS: HydricOS v0.9\n");
				kprint_color("  (", CYAN); draw_rect((cursorx*8), (cursory*8), (8*5), 8, CYAN); kmvcursor(cursorx+5, cursory);   kprint_color(")     ", CYAN); //  (    ) HydricCore
				kprint("Kernel: HydricCore v0.5\n");
				kprint_color(" (", CYAN); draw_rect((cursorx*8), (cursory*8), (8*7), 8, CYAN); kmvcursor(cursorx+7, cursory);     kprint_color(")    ", CYAN); // (      ) HydricShell
				kprint("Shell: HydricShell v0.9\n");
				kprint_color("(", CYAN); draw_rect((cursorx*8), (cursory*8), (8*9), 8, CYAN); kmvcursor(cursorx+9, cursory);       kprint_color(")   ", CYAN); //(        ) Terminal
				kprint("Terminal: HydroTerm (VBE linear framebuffer)\n");
				kprint_color("(", CYAN); draw_rect((cursorx*8), (cursory*8), (8*9), 8, CYAN); kmvcursor(cursorx+9, cursory);       kprint_color(")   ", CYAN); //(        ) Terminal Font
				kprint("Global Font: Font8x8 Basic (by dhepper on GitHub)\n");
				kprint_color("(", CYAN); draw_rect((cursorx*8), (cursory*8), (8*9), 8, CYAN); kmvcursor(cursorx+9, cursory);       kprint_color(")   ", CYAN); // (      ) DE
				kprint("DE: N/A\n"); // DE planned to be HydroVision
				kprint_color(" (", CYAN); draw_rect((cursorx*8), (cursory*8), (8*7), 8, CYAN); kmvcursor(cursorx+7, cursory);     kprint_color(")    \n", CYAN); // spectrum
				draw_spectrum((cursorx+14)*8, (cursory*8), 16, 8, 3);
				kprint("\n\n\n");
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
				kprint("format_disk                      formats all user data (except usrbin & sysbin).\n");
				kprint("full_format                      also formats usrbin and sysbin (dirs stay).\n");
				kprint("color <BgFg>                     changes the terminal color.\n");
				kprint("sysinfo                          shows system info and logo.\n");
				kprint("clear                            clears the screen with current color.\n");
				kprint("reboot                           restarts the machine.\n");
				kprint("halt                             stops the CPU for safe power off.\n");
				kprint("help                             shows this menu.\n");
				kprint("You can type a file's name (in usrbin/ or sysbin/) to execute an injected binary.\n");
			}
			else if(kstrcmp(input, "halt") == 0) {
				kprint_color("\nThe system is now safe to power down.\n\n", WHITE);
				halt_cpu();}
			else if(kstrcmp(input, "reboot") == 0) reboot();
			else if(kstrcmp(input, "cursor") == 0) {
				read_file(hydfs, disk_buffer, "system/cursor.bmp", 'r');
				u32 cursor_bg[24*24] = {0};
				int gui_old_mouse_x = mouse_x;
				int gui_old_mouse_y = mouse_y;
				int new_mouse_x = mouse_x;
				int new_mouse_y = mouse_y;
				save_bg(new_mouse_x, new_mouse_y, 24, 24, cursor_bg);
				draw_bmp32(disk_buffer, new_mouse_x, new_mouse_y, 0);
				while(1) {
					if(mouse_moved || left_clicked || right_clicked || middle_clicked) {
						__asm__ volatile("cli");
						new_mouse_x = mouse_x;
						new_mouse_y = mouse_y;
						__asm__ volatile("sti");
						if(mouse_moved) restore_bg(gui_old_mouse_x, gui_old_mouse_y, 24, 24, cursor_bg);
						
						if(left_clicked) {
							draw_pixel(new_mouse_x, new_mouse_y, kcolor_fg); left_clicked = 0;}
						if(right_clicked) {
							draw_pixel(new_mouse_x, new_mouse_y, kcolor_bg); right_clicked = 0;}
						if(middle_clicked) {
							draw_pixel(new_mouse_x, new_mouse_y, CYAN); middle_clicked = 0;}
						
						if(mouse_moved) {
							save_bg(new_mouse_x, new_mouse_y, 24, 24, cursor_bg);
							draw_bmp32(disk_buffer, new_mouse_x, new_mouse_y, 0);
							gui_old_mouse_x = new_mouse_x;
							gui_old_mouse_y = new_mouse_y;
							mouse_moved = 0;
						}
						
					}
				}
			}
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
