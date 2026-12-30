/* cf-test
purpose = "Require an enum-base on an unscoped opaque declaration."
clauses = ["dcl.enum"]
mode = "diagnose"
code = "E.enum.base"
*/
enum E { v = 42 };
struct A {
  enum E; // cf-fail
};
int main() { return int(v); }
