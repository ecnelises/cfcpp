/* cf-test
purpose = "Resolve splice-qualified template-ids and template [:r:]<...>:: qualifiers in expressions and declarations."
clauses = ["basic.splice", "temp.names"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>

template <int N> struct GlobalTpl {
  static constexpr int v = N;
};

struct Box {
  template <int N> struct Inner {
    static constexpr int val = N;
    int x = N;
  };
  template <int N> static constexpr int get() { return N; }
};

namespace N {
template <int X> struct Holder {
  static constexpr int v = X;
  int x = X;
};
} // namespace N

namespace A {
struct Box {
  template <int N> struct Inner {
    static constexpr int val = N;
  };
};
} // namespace A

namespace B {
template <int N> struct Inner {
  static constexpr int val = -1;
};
constexpr int f() { return [:^^A::Box:]::template Inner<42>::val; }
} // namespace B

template <int A> struct Outer {
  int field = A;
  struct Sub {
    int s = A;
  };
  template <int B> struct Inner {
    static constexpr int val = A + B;
    int x = A + B;
  };
};

template <std::meta::info R, std::meta::info T, int X, int Y>
int dep_run() {
  typename [:R:]::template Inner<X> a;
  template [:T:]<X>::template Inner<Y> b;
  if (a.x != X || b.x != X + Y)
    return 1;
  return [:R:]::template Inner<X>::val + template [:T:]<X>::template Inner<Y>::val;
}

int take_outer(template [:^^Outer:]<20> o, template [:^^Outer:]<20>::Sub s) {
  int template [:^^Outer:]<20>::*pm = &Outer<20>::field;
  return o.*pm + s.s;
}

int main() {
  int a = [:^^Box:]::template Inner<20>::val + [:^^Box:]::template get<22>();
  int b = [:^^Box:]::Inner<42>::val;
  int c = [:^^N:]::template Holder<42>::v;
  int d = B::f();
  int e = [:^^:::]::GlobalTpl<42>::v;
  int f = template [:^^Outer:]<20>::template Inner<22>::val;

  template [:^^Outer:]<20> o{};
  template [:^^Outer:]<20>::Sub s{};
  template [:^^Outer:]<20>::template Inner<22> x{};
  int g = take_outer(o, s);
  int h = x.x;
  int i = dep_run<^^Box, ^^Outer, 10, 12>(); // 10 + 22 = 32

  if (a != 42 || b != 42 || c != 42 || d != 42 || e != 42 || f != 42 ||
      g != 40 || h != 42 || i != 32)
    return 1;
  return 42;
}
