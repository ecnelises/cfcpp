/* cf-test
purpose = "Check lvalue copy access at the throw expression before C++26."
clauses = ["expr.prim.id.unqual", "except.throw"]
mode = "run"
result = 42
years = [20, 23]
*/
struct X {
  X() {}
  static void fail() { throw X{}; }

private:
  X(const X &) {}
};
int main() {
  try {
    X::fail();
  } catch (const X &) {
    return 42;
  }
  return 0;
}
