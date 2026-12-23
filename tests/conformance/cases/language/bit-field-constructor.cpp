/* cf-test
purpose = "A constructor mem-initializer stores each field in its own subrange."
clauses = ["class.bit","class.base.init"]
mode = "run"
result = 42
*/
struct S {
  unsigned x : 5;
  unsigned y : 6;
  S(unsigned n) : x(n), y(40) {}
};
int main() {
  S s(2);
  return s.x + s.y;
}
