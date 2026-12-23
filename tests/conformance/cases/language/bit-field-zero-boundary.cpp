/* cf-test
purpose = "A zero-width bit-field separates two adjacent memory locations."
clauses = ["class.bit","intro.memory","intro.execution"]
mode = "run"
result = 42
*/
struct S {
  unsigned a : 4;
  unsigned : 0;
  unsigned b : 6;
};
int main() {
  S s{2, 40};
  return s.a++ + s.b;
}
