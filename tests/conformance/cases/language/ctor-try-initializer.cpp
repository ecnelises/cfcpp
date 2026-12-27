/* cf-test
purpose = "A constructor handler catches an exception from a mem-initializer and can still read the constructor parameters."
clauses = ["except.pre", "except.handle", "class.base.init"]
mode = "run"
result = 42
*/
int seen;
int fail(int x) { throw x; }
struct Value {
  int n;
  Value(int a) try : n(fail(2)) {
    seen = -1;
  } catch (int delta) {
    seen = a + delta;
  }
};
int main() {
  try {
    Value v(40);
  } catch (int x) {
    return x == 2 ? seen : 1;
  }
  return 2;
}
