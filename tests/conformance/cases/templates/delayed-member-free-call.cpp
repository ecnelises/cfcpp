/* cf-test
purpose = "Use a member from a wrapper defined at namespace scope."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class T> struct M {
  int f() {
    T t;
    return t.n;
  }
};
int go(M<T> &x) { return x.f(); }
struct O {
  int get() {
    M<T> x;
    return go(x);
  }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
