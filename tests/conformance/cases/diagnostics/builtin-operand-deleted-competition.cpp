/* cf-test
purpose = "Retain a deleted conversion when comparing candidate viability."
clauses = ["over.match.oper", "over.best.ics"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct D {};
int operator+(D) { return 0; }
struct X {
  operator D() const { return {}; }
  operator int() const = delete;
};
int main() { return +X{}; } // cf-fail
