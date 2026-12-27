/* cf-test
purpose = "A friend definition is not permitted inside a local class."
clauses = ["class.friend", "class.local"]
mode = "diagnose"
code = "E.friend.definition"
*/
void outer() {
  struct Local {
    friend int value(Local) { return 1; } // cf-fail
  };
}
