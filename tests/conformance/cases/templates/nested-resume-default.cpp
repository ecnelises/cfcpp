/* cf-test
purpose = "Expand the pack in a default function argument."
clauses = ["temp.variadic", "dcl.fct.default"]
mode = "run"
result = 42
*/
template<class... U> struct Pack {
  static constexpr int n = sizeof...(U);
  using type = int;
};
template<class T, class... U> struct A {
  struct R {
    template<class... V> static int count(V...) { return sizeof...(V); }
    static int eval(int v = Pack<U...>::n) { return v; }
  };
};
using X = A<char, short, int>;
int main() { return 40 + X::R::eval(); }
