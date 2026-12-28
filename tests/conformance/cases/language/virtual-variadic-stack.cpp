/* cf-test
purpose = "Keep promoted register and stack arguments on a variadic secondary override."
clauses = ["class.virtual", "expr.call", "cstdarg.syn"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct First {
  virtual int get(int, ...) = 0;
  int x = 6;
};
struct Second {
  virtual int get(int, ...) = 0;
  int y = 3;
};
struct All : First, Second {
  int get(int n, ...) override {
    std::va_list args;
    va_start(args, n);
    int value = x + y;
    for (int i = 0; i < n; ++i) {
      value += va_arg(args, int);
      value += int(va_arg(args, double));
    }
    va_end(args);
    return value;
  }
};
int call(Second *p) { return p->get(3, 2, 3.0, 4, 6.5f, 8, 10.0); }
int main() {
  All a;
  return call(&a);
}
