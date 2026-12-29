/* cf-test
purpose = "Share one namespace class across specializations."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S *p;
};
int main() {
  X<int> a{};
  X<double> b{a.p};
  return b.p ? 1 : 42;
}
