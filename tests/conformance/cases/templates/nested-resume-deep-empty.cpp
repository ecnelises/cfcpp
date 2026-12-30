/* cf-test
purpose = "Preserve empty pack syntax across two nested class scopes."
clauses = ["temp.variadic", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class... U> struct Pack {
  static constexpr int n = sizeof...(U);
  using type = int;
};
template<class T, class... U> struct A {
  struct R {
    struct S {
      template<class... V> static int count(V...) { return sizeof...(V); }
      static int eval(int n, U...) { return n + sizeof...(U); }
    };
    static int eval(int n, U...) { return n + sizeof...(U); }
  };
};
using X = A<char>;
int main() { return X::R::S::eval(42); }
