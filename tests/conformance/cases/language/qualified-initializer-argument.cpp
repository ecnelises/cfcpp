/* cf-test
purpose = "Supply an explicit template argument to a static function."
clauses = ["dcl.ambig.res", "temp.arg.explicit"]
mode = "run"
result = 42
*/
struct X {
  template<class U> static int create(U n = 42) { return n; }
};
template<class T> struct Y : X {};
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(Y<int>::create<int>());
  return y.n;
}
