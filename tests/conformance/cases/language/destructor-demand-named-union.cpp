/* cf-test
purpose = "Do not implicitly destroy an inactive alternative of a union."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
template <class T> union X {
  T t;
  int n;
  X() : n(42) {}
  ~X() {}
};
template <class U> struct D {
  ~D() { U::missing(); }
};
int main() {
  X<D<int>> x;
  return x.n;
}
