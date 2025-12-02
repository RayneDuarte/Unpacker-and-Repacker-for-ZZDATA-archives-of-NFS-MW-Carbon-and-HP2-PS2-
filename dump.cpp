#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <conio.h>
#include <windows.h>
#include <dirent.h>
#include "dump.h"
#include "miscelaneous.h"
#include "ps2_constants.h"
#include "filenames.h"

const char *ZZDATA_NAMES[]= {"ZZDATA0.BIN", "ZZDATA1.BIN", "ZZDATA2.BIN", "ZZDATA3.BIN","ZZDATA.BIN"};
const char *LOGFILE_NAMES[]= {"ZDIR_LOG0.TXT", "ZDIR_LOG1.TXT", "ZDIR_LOG2.TXT", "ZDIR_LOG3.TXT", "ZDIR_LOG.TXT"};

void Dump_Files_From_ZZDATA(FILE *zdir, char zzdata_id)
{
	FILE *zzdata;
	FILELIST *ZZLIST;
	int zdir_len, id = zzdata_id - 48;

	zzdata = fopen(ZZDATA_NAMES[id], "rb");
	if (zzdata == NULL)
	{
		printf("Couldn't to open the ZZDATA package '%s'\n", ZZDATA_NAMES[id]);
		CloseFiles(zdir, zzdata);
		exit(1);
	}
	
	int zzdata_filescount = 0;
	zdir_len = GetFilesize(zdir);
	if (zdir_len <= hp2_zdir_len)
	{
		zzdata_filescount = (zdir_len / 12) - 1;
		fseek(zdir, 12, SEEK_SET);
	}
	else
	{
		MW_C_ZDIR TOC;
		while (ftell(zdir) < zdir_len)
		{ //calcula a quantidade de arquivos no container ZZDATA escolhido
			fread(&TOC, 1, sizeof(TOC), zdir);
			if (TOC.archive_id[0] == id) zzdata_filescount++;
		}
		rewind(zdir);
	}
	
	ZZLIST = new FILELIST [zzdata_filescount];
	if (ZZLIST == NULL)
	{
		printf("Couldn't to allocate memory to save the file infos\n");
		CloseFiles(zdir, zzdata);		
	}
	
	int index = 0, lba, filesize, hash; 
	int zdir_lba, s = 0, t = 1;
	char full_path[MAX_PATH];
	const char *path;
	char zzdata_dir[15];
	unsigned char *buff;
	FILE *f;

	strcpy(zzdata_dir, "@");
	while (ZZDATA_NAMES[id][s] != '.')
	{
		zzdata_dir[t] = ZZDATA_NAMES[id][s];
		t++;
		s++;
	}
	zzdata_dir[t] = 0;
	CreateDirectory(zzdata_dir, NULL);
	DIR *dir = opendir(zzdata_dir);
	if (!dir)
	{
		printf("Unable to create the directory '%s' to save the files to disk\n", zzdata_dir);
		CloseFiles(zdir, zzdata);
	}

	HashNameList *List = Initialise_HashList();
	if (List == NULL)
	{
		printf("Unable to allocate memory to load the filenames list and the hash list");
		CloseFiles(zdir, zzdata);
	}

	while (ftell(zdir) < zdir_len)
	{
		int zz_id;
		zdir_lba = ftell(zdir);
		if (zdir_len <= hp2_zdir_len)
		{ //para o NFS Hot Pursuit 2
			HP_ZDIR TOC;
			fread(&TOC, 1, sizeof(TOC), zdir);
			filesize = GetData(TOC.filesize);
			lba = GetData(TOC.lba);
			hash = GetHash(TOC.hash);
			zz_id = id;
		}
		else
		{ //para o NFS Most Wanted e o NFS Carbon
			MW_C_ZDIR TOC;
			fread(&TOC, 1, sizeof(TOC), zdir);
			filesize = GetData(TOC.filesize);
			lba = GetData(TOC.file_lba);
			hash = GetHash(TOC.hash);
			zz_id = GetData(TOC.archive_id);
		}
	
		if (zz_id == id)
		{
			if (filesize != 0)
			{
				lba *= SECTOR_LENGTH;
				fseek(zzdata, lba, SEEK_SET);
				buff = alloc_mem(filesize);
				fread(buff, 1, filesize, zzdata);
				path = FindNameByHash(hash, List);			

				if (path == NULL)
				{
					strcpy(full_path, zzdata_dir);
					strcat(full_path, "\\File");
					char idx[10];
					itoa(index, idx, 10);
					strcat(full_path, idx);
				}
				else
				{
					strcpy(full_path, zzdata_dir);
					strcat(full_path, "\\");
					strcat(full_path, path);
				}
				Create_Sub_Dir(full_path);
				f = fopen(full_path, "wb");
				fwrite(buff, 1, filesize, f);
				free(buff);
				fclose(f);
				StoreFileInfos(ZZLIST, index, lba, zdir_lba, full_path);
				printf("%s\n", full_path);
				index++;
			}
		}
	}
	delete[] List;
	
	Sort_Files(ZZLIST, index);
	FILE *zdir_log = fopen(LOGFILE_NAMES[id], "w");
	t = 0;
	while (t < index)
	{
		fprintf(zdir_log, "|%d|%s\n", ZZLIST[t].zdir_lba, ZZLIST[t].path);
		t++;
	}
	delete[] ZZLIST;
	fclose(zdir_log);
	printf("\n%d arquivos extraídos\n", index);
	CloseFiles(zdir, zzdata);
}

void Sort_Files(FILELIST *LIST, int filescount)
{
	int i = 0, j = 0;
   	FILELIST TMP;
	for (i = 0; i < filescount; i++)
	{  // loop n times - 1 per element
		for (j = 0; j < filescount - i - 1; j++)
	   	{ // last i elements are sorted already            
        	if (LIST[j].file_lba > LIST[j + 1].file_lba)
			{  // swop if order is broken
               TMP = LIST[j];
               LIST[j] = LIST[j + 1];
               LIST[j + 1] = TMP;
            }
		}
	}
}

void StoreFileInfos(FILELIST *ZZLIST, int index, int lba, int zdir_lba, char *path)
{
	strcpy(ZZLIST[index].path, path);
	ZZLIST[index].file_lba = lba;
	ZZLIST[index].zdir_lba = zdir_lba;
}

HashNameList *Initialise_HashList()
{
	HashNameList *List = new HashNameList[FILENAMES_LIST];
	if (List == NULL) return NULL;
	int i = 0;
	while (i < FILENAMES_LIST)
	{
		List[i].filename = filenames[i];
		List[i].hash = Generate_Hash(filenames[i]);
		i++;		
	}
	return List;
}

long int Generate_Hash(const char *filename)
{
	int l, i = 0;
	long int hash = -1;
	l = strlen(filename);
	while (i < l)
	{ //gera uma hash apartir do nome da textura
	    hash = filename[i] + 33 * hash;
	    i++;
	}
	return hash;
}

const char *FindNameByHash(long int hash, HashNameList *List)
{
	int i = 0;
	while (i < FILENAMES_LIST)
	{
		if (hash == List[i].hash) return List[i].filename;
		i++;	
	}
	return NULL;
}

void CloseFiles(FILE *zdir, FILE *zzdata)
{
	if (zdir != NULL) fclose(zdir);
	if (zzdata != NULL) fclose(zzdata);
	getch();
	exit(1);
}

int GetData(unsigned char *data)
{
	return ((data[3] << 24) | (data[2] << 16) | (data[1] << 8) | (data[0]));
}

long int GetHash(unsigned char *data)
{
	long int n1 = 0, n2 = 0, hash;
	n1 = (data[3] << 8) | (data[2]);
	n2 = (data[1] << 8) | (data[0]);
	hash = (n1 << 16) | n2;
	return hash;
}

