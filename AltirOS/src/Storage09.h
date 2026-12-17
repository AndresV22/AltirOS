#pragma once
#include <stdint.h>
namespace fs09 {
enum Status:uint8_t {Unchecked,Blank,Ready,Verified,Recovered,Protected,NoSpace,IoError,WrongLayout};
struct Report{Status status;uint32_t total,used,budget;};
extern Report report;
extern bool requested;
void inspect(bool test);
}
