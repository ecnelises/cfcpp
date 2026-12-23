/* cf-test
purpose = "Stop the default bulk put operation at the put area limit."
clauses = ["streambuf.virt.put"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
#include <streambuf>
#include <locale>
struct Buf : std::streambuf {
  char mem[4]{};
  Buf() { setp(mem, mem + 4); }
};
int main() {
  Buf b;
  std::ios s(&b);
  return s.good() && b.sputn("test?", 5) == 4 && b.mem[2] == 's' ? 42 : 0;
}
