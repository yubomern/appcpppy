// AppTestsocket.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>
#include<sstream>
#include <fstream>
#include<string>
#include <cstring>
#include <chrono>
#include <mutex>
#include <thread>
#include <map>
#include <vector>
#include <memory>
#include <algorithm>
#if defined (_WIN32)

#include <WinSock2.h>
#include <WS2tcpip.h>
#include <Windows.h>
#include <direct.h>


#endif 

#define STR_APP_LENGTH 1024 << 2 
#define AUG(x)    1<< x 


static std::mutex  logmutex_; 
static   time_t start = time(0);


typedef  struct LIST_STR; 

struct LIST_STR {

    std::vector <std::string> contents;
    int counter_file;
    char buffer[STR_APP_LENGTH];


};
typedef struct  Fileinfo Fileinfo;
struct Fileinfo {

    char buffer[STR_APP_LENGTH];
    std::string curr; 
};
static Fileinfo fileinfo{};
static LIST_STR  list_str{};



class Logger {


private  : 
    Logger() = default;
    std::ofstream off_; 
    std::ifstream in;
    std::string msg;
    std::string filename;


public  : 
    static Logger& instance() {
        logmutex_.lock();
        static Logger log; 
        return  log;
    }
    static Logger & LoggerFileName(std::string filename) {
        logmutex_.lock();
        static Logger log_(filename)  ; 
        return log_;
    }
    Logger(const Logger& logger) = delete;
    Logger& operator = (const Logger & log) = delete;
    Logger(std::string filename) : filename(filename) {};
    inline std::string  getFileName() const { return this->filename; }
    static  LIST_STR listDirectory(std::string& path)
    {

        std::vector<std::string > results; 
        std::string pathjoin = "";
        WIN32_FIND_DATAA findData; 
        HANDLE handle =INVALID_HANDLE_VALUE;
        int _counter = 0;
        pathjoin = path + "\\";
        handle = FindFirstFileA(pathjoin.c_str(), &findData);
        if (handle == INVALID_HANDLE_VALUE) {
            std::cerr << "error opening directory" << std::endl;
            return list_str;

        }

        do {

            if (strcmp(findData.cFileName, ".") != 0 && strcmp(findData.cFileName, "..") != 0) {

                results.push_back(findData.cFileName);
                _counter++;
                


            }

        } while (FindNextFileA(handle,  &findData)!=0);

        FindClose(handle);

        list_str.contents = results;
        list_str.counter_file = _counter;
        strcpy_s(list_str.buffer, path.length(), path.c_str());
        return list_str;

    }

    static std::string cwd() {
        if (_getcwd(fileinfo.buffer, sizeof(fileinfo.buffer)) !=NULL) {

            fileinfo.curr = std::string(fileinfo.buffer, sizeof(fileinfo.buffer));
            return fileinfo.curr; 
        }
        return "";

    }

    void logger_(std::string cmsg, const  std::string filename)
    {



        
        off_.open(filename, std::ios::app);
        if (!in) { std::cerr << "error open file " << std::endl;  return; }
        if(!off_) { std::cerr << "error open file " << std::endl;  return; }
        off_ << msg << " \n";



    }

    int findPatterPos(std::string& src, const std::string tag, int p, int rt)
    {

         
        size_t  srclen = src.length();
        size_t taglen =  tag.length();

        if (srclen < taglen) {

            return  -1; 
        }


    }
};



class FileReader {
public  : 
    virtual  void  read(const std::string& filename) = 0;
    virtual ~FileReader() = default;
};

static bool end_with(std::string path, std::string extension)
{

    if (path.empty() || extension.empty() || path.length() < extension.length()) return false ;

    return std::equal(extension.rbegin(), extension.rend(), path.rbegin());
}

class TextFleReader : public FileReader  {
public  :
    std::ifstream  in; 
    void read(const std::string& filename) override {
        std::string line; 
        in.open(filename);
        if (!in) { std::cerr << "error open file" << std::endl; }
        if (end_with(filename, "txt"))
        {

            while (std::getline(in, line))
            {
                std::cout << line << std::endl;
            }

        }
        else { std::cerr << "error  extension " << std::endl; }
    }


};

class BinaryFileReader : public FileReader {

public  : 
    void read(const  std::string& filename) override {
       std:: cout << filename << std::endl;
    }
};



class DataReaderEntry {


public  : 
    static std::unique_ptr <FileReader> creatReader(const std::string& filename)
    {

        if (end_with(filename, "txt")) {
            return std::make_unique<TextFleReader>();

         }
        else if(end_with (filename , "bin")) {
            std::make_unique <BinaryFileReader>();
        } else   return nullptr ;

    }
};

int main()
{
    std::cout << "Hello World!\n";


    std::cout << end_with("app.cpp", "cpp") << std::endl;
}

// Exécuter le programme : Ctrl+F5 ou menu Déboguer > Exécuter sans débogage
// Déboguer le programme : F5 ou menu Déboguer > Démarrer le débogage

// Astuces pour bien démarrer : 
//   1. Utilisez la fenêtre Explorateur de solutions pour ajouter des fichiers et les gérer.
//   2. Utilisez la fenêtre Team Explorer pour vous connecter au contrôle de code source.
//   3. Utilisez la fenêtre Sortie pour voir la sortie de la génération et d'autres messages.
//   4. Utilisez la fenêtre Liste d'erreurs pour voir les erreurs.
//   5. Accédez à Projet > Ajouter un nouvel élément pour créer des fichiers de code, ou à Projet > Ajouter un élément existant pour ajouter des fichiers de code existants au projet.
//   6. Pour rouvrir ce projet plus tard, accédez à Fichier > Ouvrir > Projet et sélectionnez le fichier .sln.
