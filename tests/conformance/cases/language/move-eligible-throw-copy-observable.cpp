/* cf-test
purpose = "Check exception copying without executing that constructor."
clauses = ["expr.prim.id.unqual", "except.throw"]
mode = "run"
result = 42
*/
int copies = 0;
struct X {
  X() {}
  X(const X &) { ++copies; }
  X(X &&) {}
};
int main() {
  try {
    X a;
    throw a;
  } catch (const X &) {
    return copies == 0 ? 42 : 1;
  }
  return 0;
}
