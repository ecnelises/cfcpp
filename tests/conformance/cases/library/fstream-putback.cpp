/* cf-test
purpose = "Undo a read in an unbuffered file and consume the same character again."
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
    std::ofstream s("answer");
    s << "*";
  }
  std::filebuf b;
  b.pubsetbuf(nullptr, 0);
  b.open("answer", std::ios::in);
  if (b.sbumpc() != '*' || b.sungetc() == std::char_traits<char>::eof())
    return 1;
  return b.sbumpc();
}
