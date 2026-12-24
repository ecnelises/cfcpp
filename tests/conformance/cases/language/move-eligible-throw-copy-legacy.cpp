/* cf-test
purpose = "Permit a non-const lvalue copy for a prvalue exception before C++26."
clauses = ["expr.prim.id.unqual", "except.throw"]
mode = "run"
result = 42
years = [20, 23]
*/
struct X {
  X() {}
  X(X &) {}
};
int main() {
  try {
    throw X{};
  } catch (const X &) {
    return 42;
  }
  return 0;
}
