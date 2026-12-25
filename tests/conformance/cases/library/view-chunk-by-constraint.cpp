/* cf-test
purpose = "A chunk predicate must accept both operands and yield a boolean-testable result."
clauses = ["range.chunk.by.overview", "range.chunk.by.view"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
struct Bad { void operator()(int, int) const; };
struct Unary { bool operator()(int) const; };
template<class F> concept Split = requires(int (&a)[2], F f) {
  std::views::chunk_by(a, f);
};
static_assert(!Split<Bad> && !Split<Unary>);
