/* cf-test
purpose = "Position at end only once and open a binary input file by string."
clauses = ["ifstream.cons","filebuf.members"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  std::string name = "answer";
  {
    std::ofstream s(name);
    s << "*z";
  }
  std::ifstream s(name, std::ios::ate | std::ios::binary);
  if (s.tellg() != std::streampos(2))
    return 1;
  s.seekg(-2, std::ios::end);
  return s.get();
}
