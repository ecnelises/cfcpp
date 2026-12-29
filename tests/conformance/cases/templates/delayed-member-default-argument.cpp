/* cf-test
purpose = "Use a default argument when calling an inline wrapper."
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
  int get(M<T> m = {}) { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
