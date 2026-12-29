/* cf-test
purpose = "Instantiate the member requested by a nested wrapper."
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
  struct I {
    int use(M<T> &x) { return x.f(); }
  };
  int get() {
    M<T> x;
    return I{}.use(x);
  }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
