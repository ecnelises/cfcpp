/* cf-test
purpose = "Reject an extern specifier on a friend function."
clauses = ["class.friend", "dcl.stc"]
mode = "diagnose"
code = "E.friend.type"
years = [20, 23, 26]
*/
struct X {
  friend extern int f(); // cf-fail
};
