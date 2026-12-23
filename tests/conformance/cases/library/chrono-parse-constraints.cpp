/* cf-test
purpose = "A parse manipulator needs a valid extraction function and cannot be moved."
clauses = ["time.parse", "time.cal.year.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
#include <sstream>
using namespace std::chrono;
struct T {};
template <class A>
concept Readable = requires(A &x) { parse("%F", x); };
static_assert(!Readable<T> && Readable<year> && Readable<minutes> &&
              !Readable<int>);
static_assert(!Readable<steady_clock::time_point>);
static_assert(!Readable<zoned_seconds>);
using M = decltype(parse("%Y", std::declval<year &>()));
static_assert(!std::is_move_constructible_v<M>);
int main() {
  year y;
  std::istringstream{"-20 76"} >> parse("%3C %y", y);
  return y == year(-1976) ? 42 : 1;
}
