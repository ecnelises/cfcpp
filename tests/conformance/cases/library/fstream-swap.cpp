/* cf-test
purpose = "Exchange two files with different pending input while preserving stream buffer identities."
clauses = ["filebuf.assign","ifstream"]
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
    std::ofstream a("a"), b("b");
    a << "A*";
    b << "Z0";
  }
  std::ifstream a("a"), b("b");
  if (a.get() != 'A' || b.peek() != 'Z' || a.peek() != '*')
    return 1;
  auto p = a.rdbuf();
  swap(a, b);
  if (p != a.rdbuf() || a.get() != 'Z')
    return 2;
  return b.get();
}
