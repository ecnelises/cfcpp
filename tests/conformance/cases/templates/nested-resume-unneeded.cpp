/* cf-test
purpose = "Keep a nested member with a missing type uninstantiated until use."
clauses = ["temp.variadic", "temp.inst"]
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
    using I = typename Pack<U...>::missing;
  };
  static int eval(int n, U...) { return n + sizeof...(U); }
};
using X = A<char, short, int>;
int main() { return X::eval(40, 1, 2); }
