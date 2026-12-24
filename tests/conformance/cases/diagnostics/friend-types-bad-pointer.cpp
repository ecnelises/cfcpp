/* cf-test
purpose = "A pointer declarator cannot appear in a friend list."
clauses = ["class.friend", "class.mem.general"]
mode = "diagnose"
code = "E.friend.type"
years = [26]
*/
struct A;
class X {
  friend A, A *; // cf-fail
};
