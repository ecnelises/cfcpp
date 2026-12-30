/* cf-test
purpose = "Substitute the enclosing pack into a nested exception specification."
clauses = ["temp.variadic", "except.spec"]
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
    static int eval(int v) noexcept(Pack<U...>::n != 42) { return v; }
  };
};
using X = A<char, short, int>;
int main() {
  static_assert(noexcept(X::R::eval(42)));
  return X::R::eval(42);
}
