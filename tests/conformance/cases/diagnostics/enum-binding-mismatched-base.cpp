/* cf-test
purpose = "Require consistent underlying types for a member enum."
clauses = ["dcl.enum"]
mode = "diagnose"
code = "E.enum.base"
*/
struct A {
  enum E : short;
};
enum A::E : int { v }; // cf-fail
int main() { return 42; }
