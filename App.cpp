#include <iostream>
#include  <fstream>
#include <sstream>
#include <string>
#include <vector>
#if defined _WIN32
#include  <Windows.h>
#include <WinSock2.h>
#include  <Windows.h>
#include <WS2tcpip.h>
#pragma comment (lib , "Ws2_32.lib")
#else 
#include <sys/socket.h>
#include <arpa/inet.h>
#include <inet/in.h>
#include <unistd.h>
#endif

#define PORT  5555
typedef struct Z  Z ;
struct Z  {
    std::string username  ; 
    std::string  password ; 
    

};

class App {
   

    private :
    
    inline  static void cleanUpapp() {
        WSACleanup();
    }
    App () =default  ;
    public  :
    static WSADATA wsdata  ;
    static sockaddr_in service_in,client_in ;
    static int wsderr ; 
    static WORD wVersionRequested ; 
    static SOCKET serverSocket ;
    static SOCKET acceptSocket;
    static  App & instance (){
        static App _app ;
        return  _app;
    }
    static  int  createConnection (const  char **err)
    {

        int flag = -1 ;
        wsderr = WSAStartup (wVersionRequested , & wsdata );
        if(wsderr !=0) {
            std::cout << "error winsock load"  <<std::endl;
            return  0 ;
        } 
        std :: cout  << "dll load found " << std::endl;
        std::cout << wsdata.szSystemStatus <<std::endl; 


        cleanUpapp() ;

        serverSocket = socket(AF_INET, SOCK_STREAM,IPPROTO_TCP);
        if(serverSocket ==INVALID_SOCKET) {
            cleanUpapp(); 
            return 0;
        }
        else std::cout  << "lient ok " <<std::endl;
        
        service_in.sin_family =AF_INET;
        service_in.sin_port = htons(PORT);
        //InetPton(AF_INET,(PCWSTR) "127.0.0.1" , &service_in.sin_addr.s_addr);
         service_in.sin_addr.s_addr = INADDR_ANY;
        if(bind(serverSocket,(sockaddr *) &service_in, sizeof(service_in)) == SOCKET_ERROR) {
              std::cout << "bind() failed:" << WSAGetLastError() << std::endl;
              closesocket(serverSocket);
            WSACleanup();
            return 0 ;
        } else std::cout <<"bind ok" <<std::endl;
        if(listen(serverSocket ,1)==SOCKET_ERROR) 


      std::cout<<"listen() : error listening on socket"<<WSAGetLastError()<<std::endl;
      else std::cout<<"Listen() is OK, I'm waiting for connctions..."<<std::endl;
      client_in.sin_family =AF_INET ;
      client_in .sin_port =htons(PORT);
      //InetPton(AF_INET,(PCWSTR) "127.0.0.1", &client_in.sin_addr.s_addr);
       client_in.sin_addr.s_addr = INADDR_ANY;
        acceptSocket = connect(serverSocket,(sockaddr *) &client_in,  sizeof(client_in) )  ;
        if(acceptSocket ==SOCKET_ERROR)
        {
            std::cout << "client connect() failed:" << WSAGetLastError() << std::endl;
        WSACleanup();
        return   0 ;
        } 
         system("color 1a") ;
         system("pause");
         WSACleanup();

        return 0 ;

    }

};
SOCKET App::serverSocket = INVALID_SOCKET;
WORD App::wVersionRequested = MAKEWORD(2,2);



int main (int argc ,  const char **argv)
{
  App app = App::instance() ;
  app.createConnection(argv);

}