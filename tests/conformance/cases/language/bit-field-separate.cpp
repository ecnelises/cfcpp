/* cf-test
purpose = "The same bit-field declaration denotes separate locations in two complete objects."
clauses = ["class.bit","intro.memory","intro.execution"]
mode = "run"
result = 42
*/
struct S {
  unsigned a : 6;
};
int main() {
  S s{2}, t{40};
  return s.a++ + t.a;
}
