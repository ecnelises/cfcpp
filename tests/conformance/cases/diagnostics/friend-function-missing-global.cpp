/* cf-test
purpose = "Require a previous declaration for an explicitly global friend."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.friend.function"
*/
struct X {
  friend int ::f(); // cf-fail
};
int main() { return 42; }
