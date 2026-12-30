/* cf-test
purpose = "Hide a global enum with an opaque class member."
clauses = ["dcl.enum", "basic.scope.class"]
mode = "run"
result = 42
*/
enum E : int { v = 1 };
struct A {
  enum E : int;
};
enum A::E : int { v = 42 };
int main() { return A::v; }
