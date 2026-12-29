/* cf-test
purpose = "The injected owner type is complete in its inline method."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class X> struct M {
  X *p;
  int f() { return p->n; }
};
struct T {
  int n = 42;
  int get() {
    M<T> m{this};
    return m.f();
  }
};
using O = T;
int main() { return O{}.get(); }
