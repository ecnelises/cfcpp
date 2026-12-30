/* cf-test
purpose = "An unrelated class conversion and a built-in arithmetic conversion can tie."
clauses = ["over.match.oper", "over.ics.rank"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct U {};
int operator-(U) { return 0; }
struct C {
  operator U() const { return {}; }
  operator int() const { return -42; }
};
int main() { return -C{}; } // cf-fail
