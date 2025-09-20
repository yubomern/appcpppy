#include "chat.hpp"




namespace socket_communication  {
      

      Client::Client() {}
      Client::Client(const std::string ip , int  port) {
        this->ip  = ip ; 
        this->port  = port ;
      } ;

      Client::~Client() {};

      void Client::Init(const std::string &ip , int port) 
      {
         client_ = socket(AF_INET  , SOCK_STREAM , IPPROTO_TCP);

         sockaddr_in server_in , client_in ;
       std:: cout <<  (this->port == port )  << std::endl; 
         if(client_ <0 ) {
            std::cout << "[Client]: ERROR establishing socket\n" << std::endl;
            exit(1);
         }
         bool  connected  =false  ; 
         int connection_attemps = 5 ;
         while ((!connected) && (connection_attemps>0)) {
               server_in.sin_family =AF_INET  ;
               server_in .sin_port =htons(port) ;
               server_in .sin_addr.s_addr =  INADDR_ANY;
               //INADDR_ANY ;

               if(connect(client_ ,  (sockaddr *)&server_in , sizeof(server_in)) == 0){
                   connected = true  ;
                   std::cout << "[Client]: Cpp socket client connected." << std::endl;

               }else {
                connection_attemps -- ;
                port ++;
                std::cout << "[Client]: Error connecting to port " << port - 1
                << ". Attepting to connect to port: " << port << std::endl;
                
               }
            


         }
      }



      void Client::send(std::string message) {
        int length = message.length() ;
        std::string lenth_str  = Client::type_tostring<int> (length) ;
         std::string(size_message_length - lenth_str.length(), '0') + lenth_str;
  //send(client_, lenth_str.c_str(), size_message_length, 0);

  // Send message
   // send(client_, message.c_str(), length, 0);
   std::cout << message <<std::endl; 
    }
    
}
