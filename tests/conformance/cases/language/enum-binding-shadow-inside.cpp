/* cf-test
purpose = "Complete an opaque declaration inside the class that introduces it."
clauses = ["dcl.enum", "basic.scope.class"]
mode = "run"
result = 42
*/
enum E { v = 1 };
struct A {
  enum E : int;
  enum E : int { v = 42 };
};
int main() { return A::v; }
