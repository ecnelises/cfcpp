/* cf-test
purpose = "Adapt a mutable dereference to the corresponding const reference"
clauses = ["const.iterators.alias"]
mode = "constexpr"
years = [23,26]
*/
#include <iterator>
static_assert(std::same_as<std::iter_const_reference_t<int *>, const int &>);
