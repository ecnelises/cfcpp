/* cf-test
purpose = "Restore expansion in the enclosing nested class after a deeper pending class."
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
    };
    static int eval(int n, U...) { return n + sizeof...(U); }
  };
};
using X = A<char, short, int>;
int main() { return X::R::eval(40, 1, 2); }
