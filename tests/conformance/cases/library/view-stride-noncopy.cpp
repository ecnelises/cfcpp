/* cf-test
purpose = "A move-only source supports base extraction only on an rvalue."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator", "coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207, __cpp_lib_generator = 202207 }
*/
#include <ranges>
#include <generator>
std::generator<int> source() { co_yield 42; }
template<class V> concept CopyBase = requires(const V &v) { v.base(); };
int main() {
  auto v = std::views::stride(source(), 2);
  static_assert(!CopyBase<decltype(v)>);
  static_assert(!std::ranges::borrowed_range<decltype(v)>);
  auto data = std::move(v).base();
  return *data.begin();
}
