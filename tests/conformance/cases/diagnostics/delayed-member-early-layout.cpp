/* cf-test
purpose = "Reject an immediate layout query before completion."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.sema"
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
  int get() { return m.f(); }
};
static_assert(sizeof(T) > 0); // cf-fail
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
