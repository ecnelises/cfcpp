/* cf-test
purpose = "Keep the hidden result slot for a multiple-inheritance member pointer separate from the secondary receiver."
clauses = ["class.virtual", "expr.call", "expr.mptr.oper", "conv.mem", "cstdarg.syn"]
mode = "run"
result = 42
*/
#include <cstdarg>
struct Left {
  int a;
  int get(int n) const { return a + n; }
};
struct Right {
  int b;
  int sum(int n) const { return b + n; }
};
struct Data : Left, Right {};
using Method = int (Data::*)(int) const;
struct First {
  virtual Method choose(int, ...) const = 0;
  int a = 3;
};
struct Second {
  virtual Method choose(int, ...) const = 0;
  int b = 4;
};
extern "C" void obtain(First **, Second **);
struct Both : First, Second {
  Method choose(int i, ...) const override {
    std::va_list args;
    va_start(args, i);
    double d = va_arg(args, double);
    auto n = va_arg(args, long long);
    int z = va_arg(args, int);
    va_end(args);
    if (a + b + i + int(d) + z != 42 || n != 0x123456789LL)
      return nullptr;
    return &Right::sum;
  }
};
Both value;
extern "C" void obtain(First **l, Second **r) {
  *l = &value;
  *r = &value;
}
int main() {
  First *l;
  Second *r;
  obtain(&l, &r);
  Data d{{12}, {35}};
  auto x = l->choose(10, 20.5, 0x123456789LL, 5);
  auto y = r->choose(10, 20.5, 0x123456789LL, 5);
  if (!x || !y || (d.*x)(4) != 39)
    return 1;
  if (r->choose(10, 20.5, 0x123456789LL, 4))
    return 2;
  return (d.*y)(7);
}
