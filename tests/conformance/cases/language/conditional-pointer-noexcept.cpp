/* cf-test
purpose = "Mixing potentially throwing and non-throwing pointers produces a potentially throwing call"
clauses = ["expr.type","conv.fctptr","expr.cond"]
mode = "run"
result = 42
*/
int yes() noexcept { return 42; }
int no() { return 0; }
int main() {
  auto fn = true ? &yes : &no;
  static_assert(!noexcept(fn()));
  return fn();
}
