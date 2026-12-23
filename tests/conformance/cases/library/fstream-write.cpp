/* cf-test
purpose = "Open the implicit output mode and release the file on close."
clauses = ["ofstream.members"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  std::ofstream out("example.txt");
  out << "abc";
  out.close();
  return out.good() && !out.is_open() ? 42 : 1;
}
