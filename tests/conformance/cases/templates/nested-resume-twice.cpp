/* cf-test
purpose = "Resume expansion after each of two member templates."
clauses = ["temp.variadic", "temp.mem"]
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
    template<class V> void g();
    static int last(int n, U...) { return n + sizeof...(U); }
  };
};
using X = A<char, short, int>;
int main() { return X::R::last(40, 1, 2); }
