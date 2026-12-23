/* cf-test
purpose = "Unary plus promotes a narrow unsigned field to int for overload resolution."
clauses = ["class.bit","conv.prom"]
mode = "run"
result = 42
*/
struct S {
  unsigned x : 6;
};
int score(int i) { return i; }
int score(unsigned n) { return 0; }
int main() {
  S s{42};
  return score(+s.x);
}
