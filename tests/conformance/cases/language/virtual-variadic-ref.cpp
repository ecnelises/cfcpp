/* cf-test
purpose = "Preserve the identity of a reference returned through a variadic secondary entry."
clauses = ["class.virtual", "expr.call", "cstdarg.syn"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct L {
  virtual int &select(int, ...) = 0;
  int a = 2;
};
struct R {
  virtual int &select(int, ...) = 0;
  int b = 3;
};
struct Pair : L, R {
  int &select(int n, ...) override {
    std::va_list args;
    va_start(args, n);
    int v = va_arg(args, int);
    va_end(args);
    return n == v ? a : b;
  }
};
void set(R *r) { r->select(11, 23) = 40; }
int main() {
  Pair x;
  set(&x);
  return x.a + x.b;
}
