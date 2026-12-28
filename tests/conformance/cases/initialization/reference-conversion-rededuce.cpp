/* cf-test
purpose = "If reference deduction fails, try copy-initialization without the reference and bind directly to the selected conversion function result."
clauses = ["dcl.init.ref", "temp.deduct.conv", "over.match.conv", "meta.rel"]
mode = "run"
result = 42
*/
#include <type_traits>
int number = 12;
int other = 30;
struct Source {
  template<class T> requires std::is_same_v<T, int>
  operator T &() const noexcept { return number; }
};
struct Move {
  template<class T> requires std::is_same_v<T, int>
  operator T &&() const { return static_cast<int &&>(other); }
};
static_assert(std::is_nothrow_convertible_v<Source, const int &>);
static_assert(std::is_nothrow_constructible_v<const int &, Source>);
static_assert(!std::is_convertible_v<Source, const int &&>);
static_assert(std::is_convertible_v<Move, const int &&>);
static_assert(!std::is_nothrow_convertible_v<Move, const int &&>);

int main() {
  const int &a = Source{};
  const int &b(Source{});
  const int &&c = Move{};
  if (&a != &number || &b != &number || &c != &other)
    return 1;
  return a + c;
}
