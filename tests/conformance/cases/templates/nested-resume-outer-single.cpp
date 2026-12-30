/* cf-test
purpose = "Use a single outer pack argument in both scopes."
clauses = ["temp.variadic", "temp.mem.func"]
mode = "run"
result = 42
*/
template<class T, class... U> struct A {
  using I = int;
  static constexpr int k = 42;
};
template<class T, class... U> struct B {
  struct R {
    template<class Z> int f(Z i) { return A<T, U...>::k + i - 42; }
  };
  R run(T &, A<T, U...> &, U...) { return R{}; }
};
using X = B<int, long>;
int main() {
  int j = 0;
  A<int, long> a;
  return X{}.run(j, a, 1L).f(42);
}
