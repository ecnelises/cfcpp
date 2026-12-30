/* cf-test
purpose = "A common enclosing union does not make integer and floating alternatives correspond."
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
    float d;
    int c;
  };
};
int main() { return !std::is_corresponding_member(&A::a, &B::d) ? 42 : 1; }
