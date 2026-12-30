/* cf-test
purpose = "Reject a union definition in an if condition."
clauses = ["stmt.pre", "stmt.if"]
mode = "diagnose"
code = "E.parse"
*/
enum Key { Good = 1 };
struct V {
  operator int() { return 42; }
};
int main() {
  if (union U { // cf-fail
        int n;
        operator bool() { return false; }
      } u = {})
    return 42;
  return 42;
}
