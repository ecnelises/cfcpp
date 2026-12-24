/* cf-test
purpose = "Exclude deleted construction, unbounded arrays and non-destructible objects."
clauses = ["specialized.construct", "specialized.destroy", "uninitialized.construct.default"]
mode = "run"
result = 42
*/
#include <memory>
struct Bad {
  Bad() = delete;
};
struct Throwing {
  ~Throwing() noexcept(false) {}
};
template <class T>
concept Make = requires(T *p) {
  std::construct_at(p);
  std::ranges::construct_at(p);
};
template <class T>
concept Init =
    requires(T *p) { std::ranges::uninitialized_default_construct_n(p, 1); };
template <class T>
concept Drop = requires(T *p) {
  std::ranges::destroy_at(p);
  std::ranges::destroy_n(p, 1);
};
static_assert(!Make<Bad> && !Make<int[]> && Make<int[2]>);
static_assert(!Init<Bad> && !Drop<Throwing> && Drop<int>);
static_assert(noexcept(std::ranges::destroy_at((int *)nullptr)));
int main() { return 42; }
