
#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include "timer.hpp"

int main(){
  {
    uint64_t c = 1134;
    uint64_t d = 1135;
    int64_t e = 0;
    std::ofstream fs("test.txt");
    if (!fs.is_open()) {
      std::cerr << "Failed to open file\n";
      return 1;
    }
    fs << "This is a test\n" << std::flush;
    Timer<std::nano> timer("Experiment1", fs, true);

    int64_t dur_cum{};
    int64_t m = 10000000;
    std::vector<int64_t> v;
    for(int i = 0; i < m; i++){
      timer.Start();
      if(c > d){
        e++;  
      }else{
        e--;
      }
      long int dur = timer.Stop();
      dur_cum += dur;
      v.push_back(dur);
    }
    timer.Start();
    std::sort(v.begin(), v.end());
    std::cout << "median time:" << v[m/2] << "ns\n";
    std::cout << "99th percentile:" << v[m*0.99] << "ns\n";
    std::cout << "average time:" << dur_cum / m << "ns\n";
    uint64_t dur = timer.Stop();
    std::cout << dur << "\n";
  };
}