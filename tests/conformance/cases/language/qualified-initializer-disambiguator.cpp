/* cf-test
purpose = "Preserve a template disambiguator after a class template-id."
clauses = ["dcl.ambig.res", "temp.names"]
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
  B y(Y<int>::template create<int>());
  return y.n;
}
