#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

typedef struct res {
	int dirnum;
	int filenum;
}res;


int cnt(const char *root, const char key){
       	int ans=0;
	for (int i=0; i<strlen(root); i++)
       		if (root[i]==key) ans++;  
   	
	return ans;
}	

res tree(const char *root, const char *key, int top){
	
	int fd;
	struct stat st;
	struct dirent dirpoint;
	char newname[100], *ptr;


	res r={0,0};
	
	//printf("trying to read %s\n", root);


	if((fd = open(root, 0)) < 0){
  	  	printf("%s [error opening dir]\n", root);
		return r;
  	}

  	if(fstat(fd, &st) < 0){
    		printf("%s [error opening dir]\n", root);
    		close(fd);
		return r;
  	}

	switch(st.type){
		case T_FILE:
			//printf("is a file\n");
			if (top==0)r.filenum=1;
			else printf("%s [error opening dir]\n", root);
		        break;	
		case T_DIR:
			strcpy(newname, root);
			ptr = newname + strlen(newname); //move to end
			*ptr++= '/';
			r.dirnum++;
			if (top==1) {
				r.dirnum=0;
				printf("%s %d\n", root, cnt(root, key[0]));
			}
			while (read(fd, &dirpoint, sizeof(dirpoint)) == sizeof(dirpoint)){
				if (dirpoint.inum!=0 && strcmp(dirpoint.name, ".") != 0 && strcmp(dirpoint.name, "..") != 0){
					
					memcpy(ptr, dirpoint.name, DIRSIZ);
					ptr[DIRSIZ] = 0;
					stat(newname, &st);
					printf("%s %d\n", newname, cnt(newname, key[0]));				
					res below=tree(newname, key, 0);
					
					r.dirnum+=below.dirnum;
					r.filenum+=below.filenum;
				}
			}
			break;
				
		 
	}	 

	close(fd);
	return r;
}


int main(int argc, char *argv[]){
	//printf("%s %s\n", argv[1], argv[2]);

	char *root=argv[1];

	int	fd[2];
	int	pid;
	
	if (pipe(fd) < 0) printf("pipe err");
	if ((pid = fork()) < 0) printf("fork err");
	else if (pid > 0){
		//parent
		close(fd[1]);
		res result;
		read(fd[0], (void *)&result, sizeof(res));
		printf("\n%d directories, %d files\n", result.dirnum, result.filenum);
		close(fd[0]);
		
	}
	else {
		//child
		close(fd[0]);
		res result=tree(root, argv[2], 1);
		write(fd[1], (void *)&result, sizeof(res));
		close(fd[1]);
		
		
	}
	
	exit(0);
}
