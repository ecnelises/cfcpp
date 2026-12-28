/* cf-test
purpose = "Propagate a thrown value from a variadic override through a secondary base call."
clauses = ["class.virtual", "expr.call", "cstdarg.syn", "except.throw"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct Base {
  virtual void invoke(int, ...) = 0;
  int x = 13;
};
struct Other {
  virtual void invoke(int, ...) = 0;
  int y = 17;
};
struct Both : Base, Other {
  void invoke(int n, ...) override {
    std::va_list a;
    va_start(a, n);
    int extra = va_arg(a, int);
    va_end(a);
    throw x + y + n + extra;
  }
};
void call(Other &b) { b.invoke(5, 7); }
int main() {
  Both b;
  try {
    call(b);
  } catch (int n) {
    return n;
  }
  return 1;
}
