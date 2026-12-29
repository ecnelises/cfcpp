/* cf-test
purpose = "Instantiate a pair containing the completed type."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class A, class B> struct Pair {
  A a;
  B b;
};
template<class X> struct M {
  int f() {
    Pair<X, int> p{};
    return p.a.n;
  }
};
struct O {
  M<T> m;
  int get() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
