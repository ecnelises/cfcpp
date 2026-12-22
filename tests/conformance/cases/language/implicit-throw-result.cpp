/* cf-test
purpose = "A throwing copy of a return object reaches a caller through another function"
clauses = ["stmt.return","class.copy.ctor"]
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
X make(const X &x) { return x; }
void test(const X &x) { (void)make(x); }
int main() {
  X x;
  try {
    test(x);
  } catch (int n) {
    return n;
  }
  return 0;
}
