/* cf-test
purpose = "Two matching potentially-overlapping members cease to correspond in N5050"
reference_requires = {__cpp_lib_is_layout_compatible = 201907}
clauses = ["class.mem", "dcl.attr.nouniqueaddr", "meta.member", "meta.rel"]
mode = "run"
result = 42
[cxx26]
result = 40
*/
#include <type_traits>
struct A { [[no_unique_address]] int n; };
struct B { int n [[no_unique_address]]; };
int main() {
  return 40 + std::is_corresponding_member(&A::n, &B::n)
            + std::is_layout_compatible_v<A, B>;
}
