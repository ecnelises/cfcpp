/* cf-test
purpose = "Move a file buffer with unconsumed characters twice and transfer ownership."
clauses = ["filebuf.cons","filebuf.assign"]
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
    s << "A*";
  }
  std::filebuf a;
  a.open("answer", std::ios::in);
  a.sbumpc();
  if (a.sgetc() != '*')
    return 1;
  std::filebuf b(std::move(a));
  std::filebuf c;
  c = std::move(b);
  return a.is_open() || b.is_open() ? 2 : c.sbumpc();
}
