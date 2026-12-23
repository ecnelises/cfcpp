/* cf-test
purpose = "Keep the stronger contiguous category but prevent indirect assignment"
clauses = ["const.iterators.alias","const.iterators.types"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <iterator>
using C = std::const_iterator<int *>;
static_assert(std::same_as<C, std::basic_const_iterator<int *>>);
static_assert(std::same_as<std::const_iterator<const int *>, const int *>);
static_assert(std::same_as<std::const_iterator<C>, C>);
static_assert(std::contiguous_iterator<C>);
static_assert(!std::output_iterator<C, int>);
static_assert(std::same_as<std::iter_reference_t<C>, const int &>);
static_assert(std::same_as<std::iter_rvalue_reference_t<C>, const int &&>);
int main() { return 42; }
