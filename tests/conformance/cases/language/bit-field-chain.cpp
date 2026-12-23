/* cf-test
purpose = "Assignment to a bit-field yields a glvalue naming the stored field."
clauses = ["class.bit"]
mode = "run"
result = 42
*/
struct S {
  unsigned a : 6;
  unsigned b : 7;
};
int main() {
  S s{};
  s.b = (s.a = 42);
  return s.b;
}
