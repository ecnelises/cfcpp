/* cf-test
purpose = "Reject a named enum definition in a while condition."
clauses = ["stmt.pre", "stmt.while"]
mode = "diagnose"
code = "E.type.elaborated"
*/
enum Key { Good = 1 };
struct V {
  operator int() { return 42; }
};
int main() {
  while (enum Code : unsigned{answer = 42} k = answer) // cf-fail
    return 42;
  return 42;
}
