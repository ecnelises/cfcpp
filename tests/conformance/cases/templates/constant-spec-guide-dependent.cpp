/* cf-test
purpose = "A deduced type of size one supplies a representable guide condition."
clauses = ["dcl.fct.spec", "expr.const", "over.match.class.deduct"]
mode = "run"
result = 42
*/
template<class T> struct X {
  int i;
};
template<class T> explicit(sizeof(T)) X(T) -> X<int>;
int main() {
  X x{char(42)};
  return x.i;
}
