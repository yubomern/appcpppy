#pragma once  

#if  defined  (_WIN32) 

#include <Windows.h>
#include <WinSock2.h>
#include <WS2tcpip.h>
#else 
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif  
#include <string>
#include <cstring>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <chrono>


#ifdef USE_OPENCV
#include <opencv2/opencv2.hpp>
#endif

namespace socket_communication {
    class Client {
       
             public  :
             template<typename T>

             static std::string type_tostring (T t) 
             {
                std::stringstream  ss ; 
                ss << t  ; 
                return  ss.str();
             } 
             Client() ;
             Client(const std::string ip="127.0.0.1" , int port = 5001) ;
            static  Client &instance (std::string ip = "127.0.0.1" , int port) {
              static Client client  (ip, port) ;
              return client ;
            } 
            ~Client();
            #ifdef USE_OPENCV
            void sendImage(cv::Mat img) ; 
            #endif  
             void Init(const std::string &ip = "127.0.0.1" , int port = 5001) ;
             void send (std::string message) ;
             std::string Receive(); 
             private:
             static std::string  ip ;
             static int port  ; 
             int client_ ; 
             const int size_message_length = 16 ;

    };

    class Timer  {

        public : 

        void stop(std::string msg) {

            std::chrono::system_clock::time_point end  =std::chrono::system_clock::now();
            std::chrono::duration <double> dur = end - t_start_ ;
            std::cout<< msg  <<   dur.count()<< std::endl ; 
        
            
        }
        void start() {
             t_start_ =std::chrono::system_clock::now() ;

        }
        std::string now () {




            time_t time_  ;
            struct tm *  timeinfo ;
            char buffer [520] ;
            time(&time_) ;
            timeinfo = localtime(&time_);
            strftime(buffer ,  sizeof(buffer) ,"%d-%m-%Y_%H:%M:%S",timeinfo ) ;
            std::string stri (buffer) ;
            return stri ; 

        }   



           private :
           std::chrono::system_clock::time_point t_start_ ; 

    }; 

};