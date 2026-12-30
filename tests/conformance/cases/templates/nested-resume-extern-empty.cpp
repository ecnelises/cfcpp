/* cf-test
purpose = "Keep the original pack through an explicit instantiation declaration and definition."
clauses = ["temp.variadic", "temp.explicit"]
mode = "run"
result = 42
*/
template<class T, class... U> struct A {
  using I = int;
  static constexpr int k = 42;
};
template<class K, class T, class... U> struct B {
  struct R {
    template<class Z> int g(Z v) { return v; }
    int f(typename A<T, U...>::I i) { return i; }
  };
  R run(T &, A<T, U...> &, U...) { return R{}; }
};
extern template struct B<A<char>, int>;
template struct B<A<char>, int>;
using X = B<A<char>, int>;
int main() {
  int j = 0;
  A<int> a;
  return X{}.run(j, a).f(42);
}
