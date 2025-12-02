#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <conio.h>
#include <locale.h>
#include "build.h"
#include "dump.h"
#include "miscelaneous.h"

void Select_ZZData(FILE *zdir, char mode);

int main()
{
	setlocale(LC_ALL, "Portuguese");

	FILE *zdir = fopen("ZDIR.BIN", "rb");
	if (zdir == NULL)
	{
		printf("Couldn't to open the ZDIR.BIN file!\n");
		getch();
		return 0;
	}
	if (GetFilesize(zdir) <= hp2_zdir_len)
		Dump_Files_From_ZZDATA(zdir, '4');

	char mode = '0';
	while (1)
	{
		if (mode != 'e' && mode != 'r' && mode != 'E' && mode != 'R')
		{
			printf("NFS (PS2) - ZZDATA Tool by Raynê Games\n\n");
			printf("Select a mode\n'e' - Dump contents from ZZDATA packages\n'r' - Build ZZDATA packages\n");
			mode = getch();
			system("cls");
		}
		if (mode == 'e' || mode == 'E')
		{
			printf("Dump files from which ZZDATA package?\n\n");
			Select_ZZData(zdir, mode);
		}
		else if (mode == 'r' || mode == 'R')
		{
			printf("Build which ZZDATA package?\n\n");
			Select_ZZData(zdir, mode);
		}
		else
		{
			printf("The selected mode '%c' is not valid!\n", mode);
			getch();
		}
		mode = '0';
		system("cls");
	}
}

void Select_ZZData(FILE *zdir, char mode)
{
	while (1)
	{
		printf("Type the ZZDATA package index number\n");
		printf("Type the 'b' key to return to the previous menu\n\n");
		printf("0 - ZZDATA0.BIN\n");
		printf("1 - ZZDATA1.BIN\n");
		printf("2 - ZZDATA2.BIN\n");
		printf("3 - ZZDATA3.BIN\n");
		char zzdata_id = getch();
		if (zzdata_id >= '0' && zzdata_id <= '3')
		{
			if (mode == 'e' || mode == 'E')
				Dump_Files_From_ZZDATA(zdir, zzdata_id);
			else Rebuild_ZZDATA(zdir, zzdata_id);
		}
		else if (zzdata_id == 'b') return;
		else
		{
			printf("ZZDATA package index is not valid!\n");
			getch();
		}
		system("cls");
	}
}

