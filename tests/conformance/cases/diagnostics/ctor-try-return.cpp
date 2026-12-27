/* cf-test
purpose = "A constructor function-try-block handler cannot return."
clauses = ["except.handle", "stmt.return"]
mode = "diagnose"
code = "E.catch.return"
*/
struct Value {
  Value() try {} catch (...) {
    return; // cf-fail
  }
};
