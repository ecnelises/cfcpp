/* cf-test
purpose = "The adaptor requires a forward source even when only one chunk is requested."
clauses = ["range.chunk.by.overview", "range.chunk.by.view"]
mode = "constexpr"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
#include <sstream>
template<class R> concept Split = requires(R &r) {
  std::views::chunk_by(r, [](int a, int b) { return a == b; });
};
static_assert(!Split<std::ranges::istream_view<int>>);
static_assert(Split<int[2]>);
