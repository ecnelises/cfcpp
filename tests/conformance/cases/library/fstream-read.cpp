/* cf-test
purpose = "Flush buffered data on destruction before formatted extraction."
clauses = ["ifstream.members","ofstream.cons"]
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
    std::ofstream out("value");
    out << 42 << '!';
  }
  std::ifstream in("value");
  int n = 0;
  in >> n;
  return in.get() == '!' ? n : 1;
}
