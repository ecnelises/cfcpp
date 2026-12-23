/* cf-test
purpose = "Use the shared external position for output and subsequent input."
clauses = ["fstream.members","filebuf.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  std::fstream s("answer", std::ios::out | std::ios::in | std::ios::trunc);
  s << 42;
  s.seekg(0, std::ios::beg);
  int n = 0;
  s >> n;
  return n;
}
