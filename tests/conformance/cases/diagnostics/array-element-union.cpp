/* cf-test
purpose = "Check an array member inside an anonymous union."
clauses = ["dcl.array", "class.union"]
mode = "diagnose"
code = "E.sema"
*/
struct S;
struct C {
  union {
    S a[2]; // cf-fail
  };
};
int main() { return 42; }
