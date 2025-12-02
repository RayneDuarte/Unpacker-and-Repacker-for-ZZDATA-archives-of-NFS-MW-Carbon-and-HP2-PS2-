#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <conio.h>
#include <windows.h>
#include <dirent.h>
#include "miscelaneous.h"
#include "dump.h"
#include "build.h"
#include "ps2_constants.h"

const char *new_zdir_path = "NEW_ZZDATA\\ZDIR.BIN";
const char *NEW_ZZDATA_PATH[] = {"NEW_ZZDATA\\ZZDATA0.BIN", "NEW_ZZDATA\\ZZDATA1.BIN", "NEW_ZZDATA\\ZZDATA2.BIN", "NEW_ZZDATA\\ZZDATA3.BIN"};
const char *LOGFILE[]= {"ZDIR_LOG0.TXT", "ZDIR_LOG1.TXT", "ZDIR_LOG2.TXT", "ZDIR_LOG3.TXT"};
const char *ZZDATA[]= {"ZZDATA0.BIN", "ZZDATA1.BIN", "ZZDATA2.BIN", "ZZDATA3.BIN"};

void Rebuild_ZZDATA(FILE *zdir, char zzdata_id)
{
	int id = zzdata_id - 48;
	FILE *zdir_log = fopen(LOGFILE[id], "rb");
	if (zdir_log == NULL)
	{
		printf("The log file '%s' was not found!\n", LOGFILE[id]);
		CloseFiles(zdir, NULL);
	}

	CreateDirectory("NEW_ZZDATA", NULL);
	DIR *dir = opendir("NEW_ZZDATA");
	if (!dir)
	{
		printf("Unable to create the directory 'NEW_ZZDATA' to create the new '%s'\n", ZZDATA[id]);
		CloseFiles(zdir, NULL);
	}

	int zdir_len = GetFilesize(zdir);
	unsigned char *buff = alloc_mem(zdir_len);
	fread(buff, 1, zdir_len, zdir);
	fclose(zdir);
	FILE *new_zdir = fopen(new_zdir_path, "wb");
	fwrite(buff, 1, zdir_len, new_zdir);
	free(buff);
	fclose(new_zdir);
	new_zdir = fopen(new_zdir_path, "rb+");

	FILE *new_zzdata = fopen(NEW_ZZDATA_PATH[id], "wb");

	FILE *f;
	int zdir_log_len, zdir_lba, t = 0;
	int lba, filesize;
	char infos[MAX_PATH], path[MAX_PATH];
	char ZDIR_LBA[10];
	zdir_log_len = GetFilesize(zdir_log);

	while (ftell(zdir_log) < zdir_log_len)
	{
		fscanf(zdir_log, "%s\n", infos);
		int i = 1, k = 0;
		while (infos[i] != '|')
		{
			ZDIR_LBA[k] = infos[i];
			i++;
			k++;
		}
		ZDIR_LBA[k] = '\0';
		zdir_lba = atoi(ZDIR_LBA);
		
		i++;
		k = 0;
		while (infos[i] != '\0')
		{
			path[k] = infos[i];
			i++;
			k++;
		}
		path[k] = '\0';
		
		f = fopen(path, "rb");
		if (f == NULL)
		{
			printf("Arquivo '%s' não encontrado!\nOperação de rebuild cancelada!\n", path);
			fclose(zdir_log);
			CloseFiles(new_zdir, new_zzdata);
		}
		filesize = GetFilesize(f);
		if (filesize > 0)
		{	
			buff = alloc_mem(filesize);
			fread(buff, 1, filesize, f);
			fwrite(buff, 1, filesize, new_zzdata);
			free(buff);
			lba = ftell(new_zzdata);
			int r = lba / SECTOR_LENGTH;
			if (r * SECTOR_LENGTH != lba) Add_Padding(new_zzdata, lba);
			lba = (lba - filesize) / SECTOR_LENGTH;
			zdir_lba += 8;
			fseek(new_zdir, zdir_lba, SEEK_SET);
			WriteUint32LE(new_zdir, lba);
			zdir_lba += 8;
			fseek(new_zdir, zdir_lba, SEEK_SET);
			WriteUint32LE(new_zdir, filesize);
			printf("%s\n", path);
		}
		fclose(f);
		t++;
	}
	fclose(zdir_log);
	printf("\n%d arquivos inseridos no novo container '%s'!\n", t, ZZDATA[id]);
	CloseFiles(new_zdir, new_zzdata);
}

void Add_Padding(FILE *file, int lba)
{
	int r;
	while (1)
	{
		lba++;
		fputc(0, file);
		r = lba / SECTOR_LENGTH;
		if (r * SECTOR_LENGTH == lba) break;
	}
}

