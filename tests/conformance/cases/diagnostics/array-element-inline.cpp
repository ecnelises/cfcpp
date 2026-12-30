/* cf-test
purpose = "Reject a definition of an inline static array of incomplete elements."
clauses = ["dcl.array", "class.static.data"]
mode = "diagnose"
code = "E.sema"
*/
struct S;
struct C {
  static inline S a[2]; // cf-fail
};
int main() { return 42; }
