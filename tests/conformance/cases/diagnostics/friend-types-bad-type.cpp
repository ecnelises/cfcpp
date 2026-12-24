/* cf-test
purpose = "Disallow a placeholder type specifier in a friend list."
clauses = ["class.friend", "class.mem.general"]
mode = "diagnose"
code = "E.friend.type"
years = [26]
*/
struct A;
class X {
  friend A, auto; // cf-fail
};
