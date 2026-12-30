/* cf-test
purpose = "Select the rvalue-qualified conversion."
clauses = ["over.built", "over.match.funcs"]
mode = "run"
result = 42
*/
struct C {
  operator int() & { return 2; }
  operator int() && { return 42; }
};
int main() { return +C{}; }
