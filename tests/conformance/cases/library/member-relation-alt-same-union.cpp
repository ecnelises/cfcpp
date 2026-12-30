/* cf-test
purpose = "Two alternatives with incompatible types do not correspond even with identical enclosing declarations."
clauses = ["meta.member", "class.union"]
mode = "run"
result = 42
*/
#include <type_traits>
struct A {
  union {
    int a;
    float b;
  };
};
struct B {
  union {
    int a;
    float b;
  };
};
int main() { return !std::is_corresponding_member(&A::a, &B::b) ? 42 : 1; }
