/* cf-test
purpose = "Resolve a class constant and a prior enumerator in the class scope."
clauses = ["dcl.enum", "basic.scope.pdecl"]
mode = "run"
result = 42
*/
struct A {
  enum E : int;
  static constexpr int k = 40;
};
enum A::E : int { v = k, w = A::v + 2 };
int main() { return A::w; }
