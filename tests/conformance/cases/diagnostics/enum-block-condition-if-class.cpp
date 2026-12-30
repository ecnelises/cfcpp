/* cf-test
purpose = "Reject a class definition in the condition of an if statement."
clauses = ["stmt.pre", "stmt.if"]
mode = "diagnose"
code = "E.parse"
*/
enum Key { Good = 1 };
struct V {
  operator int() { return 42; }
};
int main() {
  if (struct A { // cf-fail
        operator bool() { return false; }
      } a = {})
    return 42;
  return 42;
}
