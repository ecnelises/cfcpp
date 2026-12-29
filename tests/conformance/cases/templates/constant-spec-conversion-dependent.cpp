/* cf-test
purpose = "Substitution of zero permits implicit conversion from a class specialization."
clauses = ["dcl.fct.spec", "expr.const"]
mode = "run"
result = 42
*/
template<int I> struct X {
  explicit(I) operator int() const { return 42; }
};
int main() { return X<0>{}; }
