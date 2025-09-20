

#include <iostream>
#include <fstream>

#include <cstring>
#include <stack>
#include <sstream>
#include <vector>

 
#if  defined  (_WIN32) 
#include <direct.h>
#include <windows.h>
#endif
#pragma once  


#define  STR_APP_LENGTH  1024<< 2
#define  AUG  1<<2


typedef struct  {
   
      std::vector <std::string> ret ;
      int countfile  ;

}list_str ;


static list_str lst  {};

list_str  listDirectory(const std::string &path)
{


     std::cout << lst.countfile  << std::endl; 

    std::vector <std::string > ret ; 
    WIN32_FIND_DATAA findData  ;
    HANDLE handle   =INVALID_HANDLE_VALUE ;
    int counter  = 0;
     std::string searchPath  = path + "\\*"  ;
     handle  = FindFirstFileA(searchPath.c_str() , &findData) ;
    if(handle ==INVALID_HANDLE_VALUE) {
         std::cerr << "Error opening directory: " << path << std::endl;
        return lst;
    }

    do {
        if(strcmp(findData.cFileName ,  ".") !=0 && strcmp(findData.cFileName,"..") !=0)
          {ret.push_back(findData.cFileName); counter  ++ ;
        std::cout << counter  << std::endl ; }
       

    }while(FindNextFileA(handle,&findData)!=0) ;
    FindClose(handle);
    lst.ret = ret ;
    lst.countfile = counter ;
    return lst  ;
}


class AppRead  {
 

       private  :
       int a  ; 

       public   :
       AppRead() =default ;
};


typedef struct   {

    char buffer [STR_APP_LENGTH] ;
    std::string  curr ;

}FIleInfo;
static FIleInfo fileinfo  {};

std::string  getCurWorkdir(){
    
    if(_getcwd(fileinfo.buffer,sizeof(fileinfo.buffer)) !=NULL)
    {
          
         fileinfo.curr = std::string (fileinfo.buffer , sizeof(fileinfo.buffer)) ;
         return fileinfo.curr ;

    }
    else  {
        return  "";

    }

    

}

int main  ()

{


    int a  = 2 ;
    std::string path = "C:\\Users\\G702306\\Desktop\\golangzpp";
    listDirectory(path) ;

    if(!lst.ret.empty())
      {
       
        std::vector<std::string> ::iterator it = lst. ret.begin() ;
        while (it!=lst.ret.end()){
             std::cout<< *it << std::endl;
             it++ ;
        }
        std::cout <<lst.countfile << std::endl ;

         
      }else  
      std::cout << "directory empty " << std::endl ;
    
    std::cout << (a<<2) <<  "  " <<(a>> 2) << std::endl ;

}