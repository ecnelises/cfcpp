/* cf-test
purpose = "Reject two injected member enumerators with the same name."
clauses = ["basic.lookup.qual", "dcl.enum"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
struct S {
  enum A { X = 40 };
  enum B { X = 42 }; // cf-fail
};
int main() { return S::X; }
