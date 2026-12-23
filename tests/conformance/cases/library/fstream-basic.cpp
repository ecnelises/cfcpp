/* cf-test
purpose = "Use an ordinary file buffer to write and read one character."
clauses = ["filebuf.members","filebuf.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  std::filebuf b;
  if (!b.open("x", std::ios::out))
    return 1;
  b.sputc('*');
  b.close();
  b.open("x", std::ios::in);
  return b.sbumpc();
}
