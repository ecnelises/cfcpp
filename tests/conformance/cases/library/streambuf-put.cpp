/* cf-test
purpose = "Move the put pointer backwards for a correction and check exhaustion."
clauses = ["streambuf.put.area","streambuf.pub.put"]
mode = "run"
result = 42
hosted = true
*/
#include <streambuf>
#include <locale>
struct B : std::streambuf {
  char mem[5]{};
  B() { setp(mem, mem + 5); }
  void edit() {
    pbump(-1);
    sputc('!');
  }
  int used() { return pptr() - pbase(); }
};
int main() {
  B b;
  b.sputc('A');
  b.sputn("test", 4);
  b.edit();
  return b.used() == 5 && b.mem[4] == '!' && b.sputc(1) == B::traits_type::eof()
             ? 42
             : 0;
}
