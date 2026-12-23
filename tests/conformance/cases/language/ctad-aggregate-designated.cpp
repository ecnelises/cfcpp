/* cf-test
purpose = "Deduce from the selected aggregate elements when an initializer skips a member."
clauses = ["over.match.class.deduct", "dcl.type.class.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>
template <class T, class U, class Count = int> struct Seg {
  [[no_unique_address]] T start;
  Count count{1};
  [[no_unique_address]] U stop;
};
constexpr auto x = Seg{.start = 2, .stop = 39L};
static_assert(std::is_same_v<decltype(x), const Seg<int, long>>);
int main() { return x.start + x.count + x.stop; }
