#include <iostream>
#include <vector>
#include <processing.h>
#include <fstream>
/*
Программа считает частоту слов, встречающихся во всех файлах в директории 
и выводит итоговую статистику в консоль
*/

int main(int argc, char **argv) {
  // if(argc != 2)
  //   return 1;
  
  std::ofstream output("result.txt");
  bool recursive = false;
  const std::vector<KV<int, int>> input = {{1, 1}, {2, 3}, {3, 4}, {5, 1}};
  std::unordered_map<int, int> mappa = {{1, 1}, {2, 3}, {3, 4}, {5, 1}};

  auto result = AsDataFlow(input) | Transform([](const KV<int, int>& value) {
    KV<int, int> a{value.key, value.value + 100}; 
    return a;
  })
   | Filter([](const KV<int, int>& value){return value.value <= 103;});


  // using Ra = std::decay_t<decltype(*result.range_.begin())>;
  // result.begin();

  // result.

  auto second = AsDataFlow(mappa) | Join(result);

  // std::cout << second.size();

  for (const auto& el : second) {
    std::cout << el.base << ' ';
    if (el.joined) {
      std::cout << *el.joined;
    }
    std::cout << std::endl;
  }


  // for (const auto& el : second) {
  //   std::cout << el. << ' ';
  //   if (el.joined) {
  //     std::cout << *el.joined;
  //   }
  // }
    
  // Dir(argv[1], recursive) 
  //   | Filter([](std::filesystem::path& p){ return p.extension() == ".h"; })
  //   | OpenFiles()
  //   | Split("\n ,.;")
  //   | Transform(
  //       [](std::string token) { 
  //           std::transform(token.begin(), token.end(), token.begin(), [](char c){return std::tolower(c);});
  //           return token;
  //       })
  //   | AggregateByKey(
  //       0uz, 
  //       [](const std::string&, size_t& count) { ++count;},
  //       [](const std::string& token) { return token;}
  //     )
  //   | Transform([](const std::pair<std::string, size_t>& stat) { return std::format("{} - {}\n", stat.first, stat.second);})
  //   | Write(output, '\n');

    
  return 0;
}
