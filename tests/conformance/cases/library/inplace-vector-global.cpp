/* cf-test
purpose = "Persist only the live elements of a partially filled namespace constant."
clauses = ["inplace.vector.cons","basic.memobj"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
constexpr std::inplace_vector<int, 4> v{40, 2};
static_assert(v.front() == 40 && v.back() == 2);
int main() { return *v.begin() + *v.rbegin(); }
