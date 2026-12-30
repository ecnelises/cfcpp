/* cf-test
purpose = "Skip the discarded statement of a generic call operator."
clauses = ["stmt.if", "temp.inst"]
mode = "run"
result = 42
*/
int main() {
  auto f = [](auto x) {
    if constexpr (false)
      return x.missing();
    return 42;
  };
  return f(0);
}
