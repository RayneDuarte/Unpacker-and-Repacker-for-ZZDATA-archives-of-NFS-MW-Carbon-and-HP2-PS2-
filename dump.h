#define hp2_zdir_len 9720 //tamanho varia entre 5KB e 10KB aproximadamente dependendo da versão do jogo 

void Dump_Files_From_ZZDATA(FILE *zdir, char zzdata_id);

typedef struct
{
	unsigned char hash[4];
	unsigned char archive_id[4];
	unsigned char file_lba[4];
	unsigned char extra_lba[4];
	unsigned char filesize[4];
	unsigned char crc[4];
}
MW_C_ZDIR;

typedef struct
{
	unsigned char hash[4];
	unsigned char lba[4];
	unsigned char filesize[4];	
}
HP_ZDIR;

typedef struct
{
	char path[260];
	int file_lba;
	int zdir_lba;
}
FILELIST;

typedef struct
{
	long int hash;
	const char *filename;
}
HashNameList;

void Sort_Files(FILELIST *LIST, int filescount);
void StoreFileInfos(FILELIST *ZZLIST, int index, int lba, int zdir_lba, char *path);
void CloseFiles(FILE *zdir, FILE *zzdata);
long int Generate_Hash(const char *filename);
const char *FindNameByHash(long int hash, HashNameList *List);
HashNameList *Initialise_HashList();
long int GetHash(unsigned char *data);
int GetData(unsigned char *data);

