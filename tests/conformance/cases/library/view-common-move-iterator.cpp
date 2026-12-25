/* cf-test
purpose = "The adaptor cannot form a common iterator from a move-only input iterator."
clauses = ["range.common.overview", "range.common.view"]
mode = "constexpr"
*/
#include <ranges>
struct It {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  It() = default;
  It(It&&) = default;
  It& operator=(It&&) = default;
  int operator*() const;
  It& operator++();
  void operator++(int);
  friend bool operator==(const It&, std::default_sentinel_t);
};
struct V : std::ranges::view_base {
  It begin();
  std::default_sentinel_t end();
};
template<class T> concept Adapt = requires(T& v) { std::views::common(v); };
static_assert(std::ranges::input_range<V> && std::ranges::view<V>);
static_assert(!Adapt<V&>);
