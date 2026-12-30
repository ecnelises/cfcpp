/* cf-test
purpose = "Matching floating alternatives are selected by their declared type."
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
int main() { return std::is_corresponding_member(&A::b, &B::d) ? 42 : 1; }
