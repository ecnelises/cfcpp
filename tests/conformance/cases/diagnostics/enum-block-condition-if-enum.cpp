/* cf-test
purpose = "Reject an unnamed enum definition in an if condition."
clauses = ["stmt.pre", "stmt.if"]
mode = "diagnose"
code = "E.type.elaborated"
*/
enum Key { Good = 1 };
struct V {
  operator int() { return 42; }
};
int main() {
  if (enum : unsigned{answer = 42} k = answer) // cf-fail
    return 42;
  return 42;
}
