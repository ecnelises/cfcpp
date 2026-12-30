/* cf-test
purpose = "An array of the enclosing class itself cannot be a non-static member."
clauses = ["dcl.array", "class.mem"]
mode = "diagnose"
code = "E.sema"
*/
struct S;
struct C {
  C a[2]; // cf-fail
};
int main() { return 42; }
