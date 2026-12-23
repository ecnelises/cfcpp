/* cf-test
purpose = "The built-in comma operator sequences modification before adjacent bit-field reads."
clauses = ["class.bit","intro.memory","expr.comma"]
mode = "run"
result = 42
*/
struct S {
  unsigned a : 4, b : 6;
};
int main() {
  S s{2, 39};
  return (++s.a, s.a + s.b);
}
