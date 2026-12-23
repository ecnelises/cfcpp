/* cf-test
purpose = "Transfer formatting flags and pending input through move construction and assignment."
clauses = ["ofstream.cons","ifstream","filebuf.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  {
    std::ofstream s("answer");
    s << std::hex;
    std::ofstream t(std::move(s));
    if (s.is_open())
      return 1;
    t << 42;
  }
  std::ifstream a("answer");
  if (a.peek() != '2')
    return 2;
  std::ifstream b;
  b = std::move(a);
  int n = 0;
  b >> std::hex >> n;
  return b.is_open() && !a.is_open() ? n : 3;
}
