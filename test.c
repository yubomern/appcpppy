#pragma once
#if defined (_WIN32)
#include <Windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#endif

#define MAX_NBUB 1024 << 2


void  runccomande(const char  *msg)
{

    FILE *file =NULL  ;
    puts (msg);
    char buffer  [MAX_NBUB];
    file  = _popen(msg , "r") ;
    if(!file)   {perror ("error opend file"); return ;  }
    while (fgets(buffer,MAX_NBUB,file)) {

        buffer[strcspn(buffer, "\n\r")]  ='\0' ;
        buffer[strlen(msg) -2] ='\0';
        printf("%s \n" ,  buffer) ;
    }

    _pclose(file) ;

}

int main (int argc , const char  *argv[])

{

    printf("%d %s" , argc , argv[1]) ;
    
    runccomande(argv[1]);

    return  1 ;
}