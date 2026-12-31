/* cf-test
purpose = "Evaluate the volatile condition and select the const object."
clauses = ["expr.cond"]
mode = "run"
result = 42
*/
struct S {
  int i;
  operator int() const { return 0; }
};
int main() {
  const S c{42};
  volatile bool p = false;
  S x = p ? S{2} : c;
  return x.i;
}
