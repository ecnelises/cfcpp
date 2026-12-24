/* cf-test
purpose = "Prevent a friend declaration of a pointer variable."
clauses = ["class.friend", "class.mem.general"]
mode = "diagnose"
code = "E.friend.type"
years = [26]
*/
struct X {
  friend X *n; // cf-fail
};
