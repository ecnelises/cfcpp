/* cf-test
purpose = "Diagnose the selected deleted conversion."
clauses = ["over.built"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct C {
  operator int() const = delete;
};
int main() { return -C{}; } // cf-fail
