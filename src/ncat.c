/*============================================================
 *	@Author: Dylan Liu
 * 	@Last Updated At: 2026/07/27 5:21 am.
 *	@App Name : ncat
 *------------------------------------------------------------
 *	This is a hand made cat used written for learning
 *	APUE (Advanced Programming of Unix Environment)
 *	And most of the knowledges comes from the chap3 File I/O
 * 	The ref is 2nd English Edition
 *============================================================*/
#include <strings.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#define BUF_SIZE 4096
#define nil 0
char buf[BUF_SIZE];
int main(int argc,char** argv) {
	//if(argc < 2) {
	//	char msg[64] = "Too few args for the ncat";
	//	write(STDERR_FILENO,msg,strlen(msg));
	//	exit(1);
	//} Deprecated to match up with the pipe
	//TODO: To support the complex command parser in future. -- 7.27
	
	// For where argc == 1,this is usually using a redirect
	// So we need to add the redirect portability for ncat.
	if(argc == 1){
		int bkup = -1,new = -1;
		if((bkup = dup(STDIN_FILENO)) == -1){
			perror("dup");
			exit(1);
		}
		if((new = dup2(open("redirect.c",O_RDONLY),STDIN_FILENO)) == -1) {
			perror("dup2");
			exit(1);
		}
		ssize_t size = -1;	
		while((size = read(new,buf,BUF_SIZE)) > 0){
			ssize_t wsize = -1;
			if((wsize = write(STDOUT_FILENO,buf,BUF_SIZE)) == -1){
				perror("write");
				exit(1);
			}
		}
	
		if(size == -1){
			perror("read");
			exit(1);
		}
		dup2(STDIN_FILENO,0);
		exit(0);
	}
	char* pathname = argv[1];
	int catfd = -1;
	if((catfd = open(pathname,O_RDONLY)) == -1){
		perror("open");
		exit(1);
	}
	off_t offset = 0;
	if((offset = lseek(catfd,0,SEEK_SET)) == -1){
		perror("lseek");
		exit(1);
	}
	ssize_t size = -1;
	while((size = read(catfd,buf,BUF_SIZE)) > 0){
		ssize_t wsize = -1;
		if((wsize = write(STDOUT_FILENO,buf,BUF_SIZE)) == -1){
			perror("write");
			exit(1);
		}
	}
	if(size == -1){
		perror("read");
		exit(1);
	}
	int err = 0;
	if ((err = close(catfd)) != nil){
		perror("close");
		exit(1);
	}
	return 0;
}
