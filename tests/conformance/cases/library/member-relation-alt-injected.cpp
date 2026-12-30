/* cf-test
purpose = "Matching integer alternatives correspond despite a different union declaration order."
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
int main() { return std::is_corresponding_member(&A::a, &B::c) ? 42 : 1; }
