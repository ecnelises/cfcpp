/* cf-test
purpose = "Follow a class argument through a nested type."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class U> struct M {
  struct I {
    int f() { return U{}.n; }
  };
};
struct O {
  M<T>::I m;
  int get() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
