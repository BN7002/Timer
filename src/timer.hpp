#pragma once
#include <iostream>
#include <string>
#include <chrono>


namespace STDIO_COLORS{
  enum Color{
    RESET = 0,
    BLACK,
    RED,
    GREEN,
    YELLOW,
    BLUE,
    MEGENTA,
    CYAN,
    WHITE,
    BOLD_BLACK,
    BOLD_RED,
    BOLD_GREEN,
    BOLD_YELLOW,
    BOLD_BLUE,
    BOLD_MAGENTA,
    BOLD_CYAN,
    BOLD_WHITE,
  };
  static const char* const COLORS[] = {
  "\033[0m",
  "\033[30m",
  "\033[31m",
  "\033[32m",
  "\033[33m",
  "\033[34m",
  "\033[35m",
  "\033[36m",
  "\033[37m",
  "\033[1m\033[30m",
  "\033[1m\033[31m",
  "\033[1m\033[32m",
  "\033[1m\033[33m",
  "\033[1m\033[34m",
  "\033[1m\033[35m",
  "\033[1m\033[36m",
  "\033[1m\033[37m",

  };


};
using STDIO_COLORS::COLORS, STDIO_COLORS::Color;

template<typename Ratio>
concept RatioType = 
  std::same_as<Ratio, std::atto>
  || std::same_as<Ratio, std::femto>
  || std::same_as<Ratio, std::pico>
  || std::same_as<Ratio, std::nano>
  || std::same_as<Ratio, std::micro>
  || std::same_as<Ratio, std::milli>
  || std::same_as<Ratio, std::centi>
  || std::same_as<Ratio, std::deci>
  || std::same_as<Ratio, std::deca>
  || std::same_as<Ratio, std::hecto>
  || std::same_as<Ratio, std::kilo>
  || std::same_as<Ratio, std::mega>
  || std::same_as<Ratio, std::giga>
  || std::same_as<Ratio, std::tera>
  || std::same_as<Ratio, std::peta>
  || std::same_as<Ratio, std::exa>;


template<typename R>

struct ratio_name;

template<> struct ratio_name<std::atto>  { static constexpr const char* value = "as"; };
template<> struct ratio_name<std::femto> { static constexpr const char* value = "fs"; };
template<> struct ratio_name<std::pico>  { static constexpr const char* value = "ps"; };
template<> struct ratio_name<std::nano>  { static constexpr const char* value = "ns"; };
template<> struct ratio_name<std::micro> { static constexpr const char* value = "µs"; };
template<> struct ratio_name<std::milli> { static constexpr const char* value = "ms"; };
template<> struct ratio_name<std::centi> { static constexpr const char* value = "cs"; };
template<> struct ratio_name<std::deci>  { static constexpr const char* value = "ds"; };
template<> struct ratio_name<std::deca>  { static constexpr const char* value = "das"; };
template<> struct ratio_name<std::hecto> { static constexpr const char* value = "hs"; };
template<> struct ratio_name<std::kilo>  { static constexpr const char* value = "ks"; };
template<> struct ratio_name<std::mega>  { static constexpr const char* value = "Ms"; };
template<> struct ratio_name<std::giga>  { static constexpr const char* value = "Gs"; };
template<> struct ratio_name<std::tera>  { static constexpr const char* value = "Ts"; };
template<> struct ratio_name<std::peta>  { static constexpr const char* value = "Ps"; };
template<> struct ratio_name<std::exa>   { static constexpr const char* value = "Es"; };


template<RatioType Ratio>
class Timer{
  public:
    Timer(std::string&& benchmarkName, std::ostream& out, bool log)
    : benchmarkName(std::move(benchmarkName)), out(out), log(log)
        {
        Start();
    };
    ~Timer(){
        if(callInDestructor){
            Stop();
        }
        out << std::flush;
    }
    void Start(){
        callInDestructor = true;
        duration = 0;
        this->startpoint = std::chrono::high_resolution_clock::now();
    }

    uint64_t Stop(){
        using duration_t = std::chrono::duration<long, Ratio>;
        auto endpoint = std::chrono::high_resolution_clock::now();
        auto start = std::chrono::time_point_cast<duration_t>(startpoint).time_since_epoch().count();
        auto end = std::chrono::time_point_cast<duration_t>(endpoint).time_since_epoch().count();
        duration = end - start;
        if(log){
            if(&out == &std::cout){
                out << COLORS[Color::BOLD_WHITE] << "[" << benchmarkName << "] " << COLORS[Color::CYAN] << duration <<  ratio_name<Ratio>::value <<"\n" << COLORS[Color::RESET];
            }else{
                out << "[" << benchmarkName << "] " << duration <<  ratio_name<Ratio>::value <<"\n";
            }
            
        }
        callInDestructor = false;
        return duration;
    }

    std::string GetLogString(){
        std::ostringstream oss;
        oss << COLORS[Color::BOLD_WHITE] << "[" << benchmarkName << "] " << COLORS[Color::CYAN] << duration << ratio_name<Ratio>::value << "\n" << COLORS[Color::RESET];
        return oss.str();
    }
private:
    std::string benchmarkName;
    std::chrono::time_point<std::chrono::high_resolution_clock> startpoint;
    // log to console std::io
    std::ostream& out;
    bool callInDestructor = true;
    bool log{};
    uint64_t duration;
    



};



