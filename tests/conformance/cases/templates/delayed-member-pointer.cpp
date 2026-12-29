/* cf-test
purpose = "Form and invoke a pointer to a specialized member."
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
  int get() {
    auto p = &M<T>::f;
    M<T> x;
    return (x.*p)();
  }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
