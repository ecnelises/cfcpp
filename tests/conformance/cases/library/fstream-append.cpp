/* cf-test
purpose = "Each write appends even after repositioning an appending stream."
clauses = ["filebuf.members","ofstream.cons"]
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
    s << "4";
  }
  {
    std::ofstream s("answer", std::ios::app);
    s.seekp(0, std::ios::beg);
    s << '2';
  }
  std::ifstream in("answer");
  int x = 0;
  return in >> x ? x : 1;
}
