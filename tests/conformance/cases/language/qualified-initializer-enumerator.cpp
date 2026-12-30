/* cf-test
purpose = "Read an inherited enumerator from the specialization."
clauses = ["dcl.ambig.res", "dcl.enum"]
mode = "run"
result = 42
*/
struct X {
  enum { e = 42 };
};
template<class T> struct Y : X {};
struct B {
  int n;
  B(int i) : n(i) {}
};
int main() {
  B y(Y<int>::e);
  return y.n;
}
