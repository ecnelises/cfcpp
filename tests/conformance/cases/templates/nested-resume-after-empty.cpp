/* cf-test
purpose = "Remove all pack parameters in a delayed member after a member template."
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
    static int eval(int n, U...) { return n + sizeof...(U); }
  };
};
using X = A<char>;
int main() { return X::R::eval(42); }
