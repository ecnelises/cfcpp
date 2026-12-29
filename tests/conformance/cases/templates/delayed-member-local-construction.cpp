/* cf-test
purpose = "Initialize a local object using a later class definition."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class X> struct M {
  int n;
  M() : n(X{}.n) {}
};
struct O {
  int get() {
    M<T> m;
    return m.n;
  }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
