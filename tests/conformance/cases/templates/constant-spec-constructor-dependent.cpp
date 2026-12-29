/* cf-test
purpose = "Explicitness of the same constructor varies with its integer template argument."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "run"
result = 42
*/
template<int I> struct X {
  explicit(I) X(int) {}
};
int main() {
  X<0> x = 1;
  X<1> y(1);
  return 42;
}
