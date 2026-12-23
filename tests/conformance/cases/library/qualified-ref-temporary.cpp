/* cf-test
purpose = "Distinguish pointer qualification from temporary-producing scalar conversion"
clauses = ["meta.unary.prop","dcl.init.ref","conv.qual"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_reference_from_temporary = 202202}
*/
#include <type_traits>
static_assert(
    !std::reference_constructs_from_temporary_v<const int *const &, int *&>);
static_assert(std::reference_converts_from_temporary_v<double &&, int &>);
static_assert(!std::is_convertible_v<int *&, const int *&&>);
static_assert(!std::is_convertible_v<int *&&, const int *&&>);
static_assert(std::is_convertible_v<int *&&, const int *const &&>);
int main() { return 42; }
