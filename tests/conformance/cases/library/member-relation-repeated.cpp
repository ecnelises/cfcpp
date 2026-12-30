/* cf-test
purpose = "Matching and crossed selections of repeated scalar member types must differ."
clauses = ["meta.member"]
mode = "run"
result = 42
*/
#include <type_traits>

struct A {
  int n;
  int v;
};
struct B {
  int n;
  int v;
};
int main() {
  return (std::is_corresponding_member(&A::n, &B::n) &&
          std::is_corresponding_member(&A::v, &B::v) &&
          !std::is_corresponding_member(&A::v, &B::n))
             ? 42
             : 1;
}
