/* cf-test
purpose = "A memberwise temporary propagates a subobject copy exception through an ordinary call"
clauses = ["class.copy.ctor"]
mode = "run"
result = 42
*/
struct Bad {
  Bad() = default;
  Bad(const Bad &) { throw 42; }
};
struct X {
  Bad b;
};
void test(const X &x) { (void)X(x); }
int main() {
  X x;
  try {
    test(x);
  } catch (int n) {
    return n;
  }
  return 0;
}
