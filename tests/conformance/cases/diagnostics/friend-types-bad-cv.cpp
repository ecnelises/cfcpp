/* cf-test
purpose = "Disallow a cv-qualifier sequence in a friend list."
clauses = ["class.friend", "class.mem.general"]
mode = "diagnose"
code = "E.friend.type"
years = [26]
*/
struct A;
class X {
  friend A, const A; // cf-fail
};
