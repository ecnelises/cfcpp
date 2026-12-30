/* cf-test
purpose = "Continue after two pending classes with separate templates."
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
  struct S {
    template<class... V> static int count(V...) { return sizeof...(V); }
  };
  static int f(typename Pack<U...>::type v) { return v; }
};
using X = A<char>;
int main() { return X::f(42); }
