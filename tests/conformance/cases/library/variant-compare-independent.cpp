/* cf-test
purpose = "Inequality invokes the contained inequality even when equality is also true"
clauses = ["variant.relops"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
struct S {
  int i;
  constexpr bool operator==(S) const { return true; }
  constexpr bool operator!=(S) const { return true; }
};
int main() {
  std::variant<int, S> a = S{42}, b = S{7};
  return (a == b) && (a != b) ? 42 : 0;
}
