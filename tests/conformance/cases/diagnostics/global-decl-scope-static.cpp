/* cf-test
purpose = "Reject a static specifier in a friend declaration."
clauses = ["class.friend", "dcl.stc"]
mode = "diagnose"
code = "E.friend.type"
*/
int f();
class B {
  friend static int ::f(); // cf-fail
};
int main() { return 42; }
