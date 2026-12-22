/* cf-test
purpose = "An array initialized from a glvalue can propagate an exception from its element copy"
clauses = ["dcl.init.aggr","except.ctor"]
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
void test(const X &x) { X values[]{x}; }
int main() {
  X x;
  try {
    test(x);
  } catch (int n) {
    return n;
  }
  return 0;
}
