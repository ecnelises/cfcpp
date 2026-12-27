/* cf-test
purpose = "A return within a nested statement in a constructor function handler remains ill-formed."
clauses = ["except.handle", "stmt.return"]
mode = "diagnose"
code = "E.catch.return"
*/
struct Value {
  Value(int n) try {} catch (int) {
    if (n)
      return; // cf-fail
  }
};
