/* cf-test
purpose = "Tell and seek relative to the next unconsumed byte after peek."
clauses = ["filebuf.virtuals"]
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
    std::ofstream s("answer", std::ios::binary);
    s << "A*B";
  }
  std::ifstream s("answer", std::ios::binary);
  if (s.get() != 'A' || s.peek() != '*')
    return 1;
  auto here = s.tellg();
  if (here != std::streampos(1))
    return 2;
  s.seekg(1, std::ios::cur);
  if (s.get() != 'B')
    return 3;
  s.seekg(here);
  return s.get();
}
