/* cf-test
purpose = "The integer literal zero and nullptr have nullptr_t as their composite type"
clauses = ["expr.type","conv.ptr","expr.cond"]
mode = "run"
result = 42
*/
int main() {
  auto n = true ? (0u) : nullptr;
  int *p = n;
  return !p && n == nullptr ? 42 : 1;
}
