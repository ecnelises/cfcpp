/* cf-test
purpose = "Forward the hidden class result address when two secondary bases share a variadic method."
clauses = ["class.virtual", "expr.call", "cstdarg.syn"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct Values {
  int x, y, z;
};
struct Anchor {
  virtual void push() {}
  int x = 3;
};
struct First {
  virtual Values load(int, ...) const = 0;
  int y = 7;
};
struct Other {
  virtual Values load(int, ...) const = 0;
  int z = 9;
};
struct T : Anchor, First, Other {
  Values load(int a, ...) const override {
    std::va_list args;
    va_start(args, a);
    int b = va_arg(args, int);
    auto c = va_arg(args, double);
    va_end(args);
    return {x + a, y + b, z + int(c)};
  }
};
Values call(const Other *p) { return p->load(11, 5, 7.5f); }
int main() {
  T obj;
  auto v = call(&obj);
  return v.x == 14 && v.y == 12 ? v.x + v.y + v.z : 1;
}
