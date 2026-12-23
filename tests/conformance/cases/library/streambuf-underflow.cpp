/* cf-test
purpose = "Refill on demand and distinguish negative availability from data awaiting extraction."
clauses = ["streambuf.virt.get"]
mode = "run"
result = 42
hosted = true
*/
#include <streambuf>
#include <locale>
struct S : std::streambuf {
  char a[4] = "xyz";
  int hits = 0;
  int_type underflow() override {
    if (hits++)
      return traits_type::eof();
    setg(a, a, a + 3);
    return traits_type::to_int_type(a[0]);
  }
  std::streamsize showmanyc() override { return hits ? -1 : 3; }
};
int main() {
  S s;
  if (s.in_avail() != 3 || s.sbumpc() != 'x' || s.in_avail() != 2)
    return 1;
  char tail[3]{};
  return s.sgetn(tail, 3) == 2 && tail[0] == 'y' && tail[1] == 'z' &&
                 s.in_avail() == -1
             ? 42
             : 0;
}
