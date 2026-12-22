/* cf-test
purpose = "Reference-from-temporary traits distinguish prvalues, existing references, scalar conversions and explicit user conversions."
clauses = ["meta.unary.prop","class.temporary","over.match.ref"]
mode = "constexpr"
years = [23,26]
reference_requires = { __cpp_lib_reference_from_temporary = 202202 }
*/
#include <type_traits>
struct Wrapper { int n; operator int&() { return n; } };
struct Explicit { explicit operator int() const { return 42; } };
using R = const int&;
static_assert(std::reference_constructs_from_temporary_v<R,int>);
static_assert(!std::reference_constructs_from_temporary_v<R,int&&>);
static_assert(std::reference_converts_from_temporary_v<R,short&>);
static_assert(!std::reference_converts_from_temporary_v<int&,int>);
static_assert(!std::reference_converts_from_temporary_v<R,Wrapper>);
#if __cplusplus >= 202603L
static_assert(std::reference_constructs_from_temporary_v<R,Explicit>);
#else
static_assert(!std::reference_constructs_from_temporary_v<R,Explicit>);
#endif
static_assert(!std::reference_converts_from_temporary_v<R,Explicit>);
