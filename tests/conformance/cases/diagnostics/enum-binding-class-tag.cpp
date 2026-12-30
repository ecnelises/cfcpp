/* cf-test
purpose = "Reject a class tag used as an enumeration name."
clauses = ["dcl.type.elab", "dcl.enum"]
mode = "diagnose"
code = "E.sema"
*/
struct A {
  struct E {};
};
enum A::E e; // cf-fail
int main() { return 42; }
