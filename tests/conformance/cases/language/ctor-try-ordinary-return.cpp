/* cf-test
purpose = "An ordinary handler in a constructor can return to the caller after successful initialization."
clauses = ["except.handle", "except.pre", "stmt.return"]
mode = "run"
result = 42
*/
struct Value {
  int n;
  Value() try : n(40) {
    try {
      throw 2;
    } catch (int delta) {
      n += delta;
      return;
    }
  } catch (...) {
    throw;
  }
};
int main() { return Value{}.n; }
