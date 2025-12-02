#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <windows.h>
#include "miscelaneous.h"

void Create_Sub_Dir(char *dir)
{
	char path[MAX_PATH];
	int k = 0, m = 0, n = 0, directory = 0;
	while (dir[k] != '\0')
	{
		if (dir[k] == 0x5C) directory++;
		k++;
	}
	k = 0;
	while (k < directory)
	{
		if (k > 0)
		{
			path[n] = 0x5C;
			n++;
		}
		while (dir[m] != 0x5C)
		{
			path[n] = dir[m];
			m++;
			n++;
		}
		path[n] = '\0';
		CreateDirectory(path, NULL);
		m++;
		k++;
	}
}

int GetFilesize(FILE *f)
{
	fseek(f, 0, SEEK_END);
	int size = ftell(f);
	rewind(f);
	return size;
}

unsigned char *alloc_mem(int filesize)
{
	return ((unsigned char*)malloc(sizeof(unsigned char)* filesize));
}

void WriteUint32LE(FILE *f, int n)
{
	unsigned char data[4];
	data[0] = n;
	data[1] = n >> 8;
	data[2] = n >> 16;
	data[3] = n >> 24;
	fwrite(data, 1, 4, f);
}

