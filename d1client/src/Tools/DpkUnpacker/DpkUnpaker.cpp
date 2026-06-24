// by chyaya 2007.10.30
#include "VirtualFileSystem.h"
#include <stdio.h>
#include <fcntl.h>

int main(int argc, char **argv)
{
	printf("*******************\n");
	printf("  Softon Ent\n");
	printf("  Dpk Unpaker 0.2\n");
	printf("*******************\n");
	

#ifndef _DEBUG
	printf("Check argument: ");

	if(argc < 3)
	{
		printf("ERROR!\n");
		return 0;
	}

	char* dpkName = argv[1];
#else
	char* dpkName = "dklegend";
#endif

	printf("%s\n", dpkName);
	
	printf("Open virtual file system: ");

	VirtualFileSystem vfs;

	if(!vfs.Start(dpkName, O_RDONLY))
	{
		printf("ERROR!\n");
		return 0;
	}

	printf("OK\n");

	CNFS* nfs = vfs.GetNFS();

	char* pattern = argv[2];

	nfs_glob_t  tt;
	tt.gl_offs = 0;
	nfs->glob(pattern, GLOB_DOOFS, NULL, &tt);

	printf("Patern matching(%s): %d\n", pattern, tt.gl_pathc);
	
	for(int i = tt.gl_offs; i < tt.gl_pathc + tt.gl_offs; i++)
	{	
		char *fileName = tt.gl_pathv[i];

		vfs.CreateRealFile(fileName, fileName);

		printf("(%5d/%5d) %s\n", i + 1, tt.gl_pathc, fileName);
	}

	nfs->glob_free(&tt);

	printf("Unpacking success!\n");

	getchar();

	return 1;
}