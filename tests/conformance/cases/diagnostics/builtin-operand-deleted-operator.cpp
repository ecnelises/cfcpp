/* cf-test
purpose = "A selected deleted operator cannot fall back to a built-in."
clauses = ["over.match.oper"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct X {
  operator int() const { return 42; }
  int operator+() const = delete;
};
int main() { return +X{}; } // cf-fail
