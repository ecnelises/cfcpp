/* cf-test
purpose = "Call a member through a mutable field in a const wrapper."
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
  mutable M<T> m;
  int get() const { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
