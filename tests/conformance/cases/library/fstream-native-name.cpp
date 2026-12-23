/* cf-test
purpose = "Open files through the platform native character pointer overload."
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
#if defined(_WIN32)
  std::ofstream s(L"wide.txt");
  s << '*';
  s.close();
  std::ifstream t;
  t.open(L"wide.txt");
  return t.get();
#else
  std::ofstream s("wide.txt");
  s << '*';
  s.close();
  std::ifstream t;
  t.open("wide.txt");
  return t.get();
#endif
}
