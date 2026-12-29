/* cf-test
purpose = "Taking the address still requires a definition."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class T> struct M {
  int f() {
    T t; // cf-fail
    return t.n;
  }
};
struct O {
  int get() {
    auto p = &M<T>::f;
    M<T> x;
    return (x.*p)();
  }
};
int main() { return 42; }
