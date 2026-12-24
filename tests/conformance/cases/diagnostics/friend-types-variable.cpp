/* cf-test
purpose = "Prevent a friend declaration from defining a variable."
clauses = ["class.friend", "class.mem.general"]
mode = "diagnose"
code = "E.friend.type"
years = [26]
*/
struct X {
  friend int n; // cf-fail
};
