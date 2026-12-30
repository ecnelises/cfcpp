/* cf-test
purpose = "Reject an incomplete non-static array member."
clauses = ["dcl.array", "class.mem"]
mode = "diagnose"
code = "E.sema"
*/
struct S;
struct C {
  S a[2]; // cf-fail
};
int main() { return 42; }
