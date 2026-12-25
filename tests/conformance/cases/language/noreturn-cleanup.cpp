/* cf-test
purpose = "A throwing local destructor interrupts the return from a noreturn function"
clauses = ["dcl.attr.noreturn", "except.ctor", "stmt.return"]
mode = "run"
result = 42
*/
struct Cleanup {
  ~Cleanup() noexcept(false) { throw 42; }
};
[[noreturn]] void quit() {
  Cleanup c;
  return;
}
int main() {
  try { quit(); }
  catch (int n) { return n; }
  return 0;
}
