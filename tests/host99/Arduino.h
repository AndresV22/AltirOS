#pragma once
// Minimal Arduino String adapter for the host-side locale tests.
#include <cstdint>
#include <cstring>
#include <string>
class String:public std::string {
 public:
 using std::string::string;
 void concat(const char* s,size_t n){append(s,n);}
};
