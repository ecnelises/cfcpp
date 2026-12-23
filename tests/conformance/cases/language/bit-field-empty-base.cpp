/* cf-test
purpose = "An empty base and a bit-field can start at the same address."
clauses = ["class.bit","class.prop"]
mode = "run"
result = 42
*/
struct Empty {};
struct S : Empty {
  unsigned n : 6;
  char tail;
};
int main() {
  S s{{}, 40, 2};
  return s.n + s.tail;
}
