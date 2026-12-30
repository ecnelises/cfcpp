/* cf-test
purpose = "Substitute the enclosing pack in a default member initializer."
clauses = ["temp.variadic", "class.mem"]
mode = "run"
result = 42
*/
template<class... U> struct Pack {
  static constexpr int n = sizeof...(U);
  using type = int;
};
template<class T, class... U> struct A {
  struct R {
    template<class T2> using P = T2;
    int n = Pack<U...>::n;
  };
};
using X = A<char, short, int>;
int main() { return X::R{}.n + 40; }
