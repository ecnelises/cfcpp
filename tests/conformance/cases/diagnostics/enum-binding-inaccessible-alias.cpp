/* cf-test
purpose = "Reject an alias that names an inaccessible enumeration."
clauses = ["dcl.type.elab", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  enum E { v };
};
using E = enum A::E; // cf-fail
int main() { return 42; }
