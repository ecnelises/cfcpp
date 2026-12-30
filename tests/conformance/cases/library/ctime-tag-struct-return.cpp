/* cf-test
purpose = "Return a timespec by value through its C++ name after passing it by its C tag."
clauses = ["ctime.syn", "expr.call"]
mode = "run"
result = 42
*/
#include <time.h>
#include <ctime>
std::timespec adjust(struct timespec in) {
  in.tv_sec += 12;
  return in;
}
int main() {
  timespec t{30, 0};
  return int(adjust(t).tv_sec);
}
