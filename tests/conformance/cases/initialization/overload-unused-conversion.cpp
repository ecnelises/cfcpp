/* cf-test
purpose = "Prefer an exact match over unusable conversions and keep conversion traits false."
clauses = ["over.best.ics", "over.ics.rank", "meta.rel"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Ambiguous {
  operator short() const;
  operator unsigned short() const;
};
struct Deleted {
  operator int() const = delete;
};
struct Sink {
  Sink(Deleted) = delete;
};
static_assert(!std::is_convertible_v<Ambiguous, int>);
static_assert(!std::is_convertible_v<Deleted, int>);
static_assert(!std::is_convertible_v<Deleted, Sink>);
int pick(int);
int pick(Sink);
constexpr int pick(const Ambiguous &) { return 20; }
constexpr int pick(const Deleted &) { return 22; }
int main() {
  return pick(Ambiguous{}) + pick(Deleted{});
}
