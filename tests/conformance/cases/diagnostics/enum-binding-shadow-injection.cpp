/* cf-test
purpose = "Do not inherit the outer enumeration's values in a new class enum."
clauses = ["dcl.enum", "basic.scope.class"]
mode = "diagnose"
code = "E.lookup.name"
*/
enum E : int { v = 1 };
struct A {
  enum E : int;
};
int main() { return A::v; } // cf-fail
