/* cf-test
purpose = "A virtual wrapper can call a delayed nonvirtual member."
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
  virtual int get() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
