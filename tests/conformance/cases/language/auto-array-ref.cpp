/* cf-test
purpose = "Preserve the element qualifiers and bounds of the referred array."
clauses = ["dcl.type.auto.deduct", "dcl.array", "dcl.ref"]
mode = "run"
result = 42
*/
#include <type_traits>
int main() {
  const int data[2][3] = {{1, 2, 3}, {4, 5, 42}};
  auto(&ref)[2][3] = data;
  static_assert(std::is_same_v<decltype(ref), const int(&)[2][3]>);
  auto(*p)[3] = data;
  return p == ref ? ref[1][2] : 0;
}
