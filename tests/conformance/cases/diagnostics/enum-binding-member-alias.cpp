/* cf-test
purpose = "Reject a type alias at the end of the elaborated name."
clauses = ["dcl.type.elab", "dcl.typedef"]
mode = "diagnose"
code = "E.type.elaborated"
*/
struct A {
  enum E { v };
  using Alias = E;
};
enum A::Alias a; // cf-fail
int main() { return 42; }
