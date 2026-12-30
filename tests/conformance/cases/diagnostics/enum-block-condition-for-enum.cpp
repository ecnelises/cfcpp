/* cf-test
purpose = "Reject an enum definition without a fixed base in a for condition."
clauses = ["stmt.pre", "stmt.for"]
mode = "diagnose"
code = "E.lookup.type"
*/
enum Key { Good = 1 };
struct V {
  operator int() { return 42; }
};
int main() {
  for (; enum {answer = 42} k = answer;) // cf-fail
    return 42;
  return 42;
}
