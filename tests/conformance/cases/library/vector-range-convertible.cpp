/* cf-test
purpose = "Constrain range assignment to implicitly convertible elements."
clauses = ["vector.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <vector>
#include <type_traits>
struct E {
  explicit E(int);
};
template <class R>
concept Assignable = requires(std::vector<E> &v, R &r) { v.assign_range(r); };
static_assert(!Assignable<int[2]>);
static_assert(Assignable<E[3]>);
int main() { return 42; }
