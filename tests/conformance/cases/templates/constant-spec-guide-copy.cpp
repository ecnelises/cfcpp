/* cf-test
purpose = "A false condition on a deduction guide permits copy-list-initialization."
clauses = ["dcl.fct.spec", "expr.const", "over.match.class.deduct"]
mode = "run"
result = 42
*/
template<class T> struct X {
  int i;
};
template<class T> explicit(sizeof(T) == 1) X(T) -> X<int>;
int main() {
  X x = {42};
  return x.i;
}
