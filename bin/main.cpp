#include <algorithm>
#include <format>
#include <iostream>


#include "Processing.h"

/*
Программа считает частоту слов, встречающихся во всех файлах в директории 
и выводит итоговую статистику в консоль
*/

int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  
  bool recursive = false;
  Dir(argv[1], recursive) 
    | Filter([](const std::filesystem::path& p){ return p.extension() == ".txt"; })
    | OpenFiles()
    | Split("\n ,.;")
    | Transform([](std::string token) {
      std::transform(token.begin(), token.end(), token.begin(),
                     [](unsigned char c) { return std::tolower(c); });
      return token;})
    | AggregateByKey(
        0uz, 
        [](const std::string&, size_t& count) { ++count;},
        [](const std::string& token) { return token;}
      )
    | Transform([](const std::pair<std::string, size_t>& stat) { return std::format("{} - {} \n", stat.first, stat.second);})
    | Out(std::cout);

  // std::vector<std::stringstream> files(1);
  // files[0] << "1,,,2 3 4 5";
  // auto result = AsDataFlow(files) | Split(",") | AsVector();

  // for (auto elem: result) {
  //   std::cout << '"' << elem << '"' << std::endl;
  // }
  
  return 0;
}
