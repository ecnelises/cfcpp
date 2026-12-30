/* cf-test
purpose = "Keep an ill-formed nested member uninstantiated for an empty pack."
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
using X = A<char>;
int main() { return X::eval(42); }
