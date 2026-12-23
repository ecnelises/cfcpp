/* cf-test
purpose = "Writing one field preserves adjacent initialized bits during compound updates."
clauses = ["class.bit"]
mode = "run"
result = 42
*/
struct F {
  unsigned a : 5;
  unsigned b : 6;
};
int main() {
  F x{3, 2};
  x.b = 40;
  x.a -= 1;
  return x.a + x.b;
}
