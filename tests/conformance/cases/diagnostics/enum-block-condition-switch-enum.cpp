/* cf-test
purpose = "Reject a named enum definition in a switch condition."
clauses = ["stmt.pre", "stmt.switch"]
mode = "diagnose"
code = "E.type.elaborated"
*/
enum Key { Good = 1 };
struct V {
  operator int() { return 42; }
};
int main() {
  switch (enum Code : unsigned{answer = 42} k = answer) { // cf-fail
  default:
    return 42;
  }
}
