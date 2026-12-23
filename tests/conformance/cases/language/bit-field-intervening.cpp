/* cf-test
purpose = "An ordinary data member separates two sequences of bit-fields."
clauses = ["class.bit","intro.memory","intro.execution"]
mode = "run"
result = 42
*/
struct S {
  unsigned a : 5;
  int n;
  unsigned b : 6;
};
int main() {
  S s{2, 0, 40};
  return s.a++ + s.b;
}
