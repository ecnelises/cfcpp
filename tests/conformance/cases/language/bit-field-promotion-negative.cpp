/* cf-test
purpose = "Subtraction after promotion of a narrow unsigned field uses signed int."
clauses = ["class.bit","conv.prom"]
mode = "run"
result = 42
*/
struct S {
  unsigned n : 4;
};
int main() {
  S s{3};
  return s.n - 5 < 0 ? 42 : 0;
}
