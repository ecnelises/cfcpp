/* cf-test
purpose = "Prefer a directly viable member operator to a built-in requiring conversion."
clauses = ["over.match.oper"]
mode = "run"
result = 42
*/
struct C {
  operator int() const { return 0; }
  int operator+() const { return 42; }
};
int main() { return +C{}; }
