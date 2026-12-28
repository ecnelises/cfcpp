/* cf-test
purpose = "Adjust a variadic receiver across a base larger than an eight-bit displacement."
clauses = ["class.virtual", "expr.call", "cstdarg.syn"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct First {
  virtual int get(int, ...) = 0;
  char bytes[512];
};
struct Second {
  virtual int get(int, ...) = 0;
  int y = 12;
};
struct Join : First, Second {
  int get(int n, ...) override {
    std::va_list ap;
    va_start(ap, n);
    int v = va_arg(ap, int);
    va_end(ap);
    return n + v + bytes[510] + y;
  }
};
int use(Second &s) { return s.get(8, 12); }
int main() {
  Join a;
  a.bytes[510] = 10;
  return use(a);
}
