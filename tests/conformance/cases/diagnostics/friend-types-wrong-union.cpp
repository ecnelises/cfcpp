/* cf-test
purpose = "Diagnose an incompatible union key."
clauses = ["class.friend", "dcl.type.elab"]
mode = "diagnose"
code = "E.friend.type"
years = [26]
*/
struct A;
struct B;
class X {
  friend A, union B; // cf-fail
};
