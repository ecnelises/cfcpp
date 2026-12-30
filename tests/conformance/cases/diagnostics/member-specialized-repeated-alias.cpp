/* cf-test
purpose = "Reject an ordinary constructor named with the alias after the qualifier."
clauses = ["class.qual", "class.ctor"]
mode = "diagnose"
code = "E.member.definition"
*/
struct A {
  A();
};
using B = A;
B::B() {} // cf-fail
int main() { return 42; }
