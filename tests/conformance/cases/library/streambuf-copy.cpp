/* cf-test
purpose = "Copy, exchange and assign buffer areas without changing the original data."
clauses = ["streambuf.assign","streambuf.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <streambuf>
#include <locale>
struct B : std::streambuf {
  B(char *p) { setg(p, p, p + 2); }
  B(const B &) = default;
  B &operator=(const B &) = default;
  void change(B &b) { swap(b); }
};
int main() {
  char x[3] = "ab", y[3] = "cd";
  B a(x), b(y);
  B c = a;
  b.change(a);
  if (c.sbumpc() != 'a' || b.sgetc() != 'a' || a.sgetc() != 'c')
    return 1;
  b = c;
  return b.sgetc() == 'b' && c.sgetc() == 'b' ? 42 : 2;
}
