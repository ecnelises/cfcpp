/* cf-test
purpose = "Repeated calls to one specialization share a definition."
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
struct O {
  M<T> m;
  int get() { return m.f() + m.f() - 42; }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
