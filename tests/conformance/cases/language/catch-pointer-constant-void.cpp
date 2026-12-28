/* cf-test
purpose = "A constexpr handler converting an object pointer to void retains its original type for recovery."
clauses = ["except.handle", "expr.const", "conv.ptr", "expr.static.cast"]
years = [26]
mode = "run"
result = 42
*/
constexpr int test() {
  int n = 42;
  try {
    throw &n;
  } catch (const void *v) {
    return *static_cast<const int *>(v);
  } catch (...) {
    return 1;
  }
  return 2;
}
static_assert(test() == 42);
int main() { return test(); }
