/* cf-test
purpose = "Reject an elaborated friend name that denotes an alias."
clauses = ["class.friend", "dcl.type.elab"]
mode = "diagnose"
code = "E.friend.type"
years = [26]
*/
struct A;
using B = A;
class X {
  friend class B; // cf-fail
};
