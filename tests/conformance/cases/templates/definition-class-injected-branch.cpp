/* cf-test
purpose = "Construct an object of the current instantiation in both arms of a constexpr if."
clauses = ["dcl.init", "temp.local"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int n;
  A(int m) : n(m) {}
  A(void *, bool, int m) : n(m) {}
  int f() {
    if constexpr (sizeof(T) > 0) {
      static const A x(nullptr, false, 42);
      return x.n;
    } else {
      static const A x(42);
      return x.n;
    }
  }
};
int main() { return A<int>(42).f(); }
