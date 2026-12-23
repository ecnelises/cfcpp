/* cf-test
purpose = "A nested class separates its bit-field from one belonging to its enclosing class."
clauses = ["class.bit","intro.memory","intro.execution"]
mode = "run"
result = 42
*/
struct S {
  unsigned a : 4;
};
struct T {
  S s;
  unsigned b : 6;
};
int main() {
  T x{{2}, 40};
  return x.s.a++ + x.b;
}
