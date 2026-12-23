/* cf-test
purpose = "Preserve inactive tail storage in an automatic constexpr object."
clauses = ["inplace.vector.modifiers","inplace.vector.overview"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
years = [26]
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
int main() {
  constexpr std::inplace_vector<int, 4> v{42};
  return v.data()[1]; // cf-fail
}
