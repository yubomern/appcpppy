#include <iostream>
#include <string>




int main () 
{


    std::string str = "Hello" ;
    std::cout << str << std::endl ;
    std::string m1 = std::move(str) ;
    std::cout << m1 << std::endl ;
    std::cout << str << std::endl ;
    return 0 ;
}