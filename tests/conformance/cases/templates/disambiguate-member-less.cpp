/* cf-test
purpose = "Keep comparison with an object member available without a disambiguator."
clauses = ["temp.names", "expr.ref"]
mode = "run"
result = 42
*/
struct X {
  int a = 1;
};
int main() {
  X x;
  return x.a < 3 ? 42 : 1;
}
