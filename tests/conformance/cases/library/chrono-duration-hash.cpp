/* cf-test
purpose = "Enable duration and time point hashes exactly when the stored type supports hashing."
clauses = ["time.hash", "time.duration", "time.point"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <chrono>
#include <unordered_set>
using namespace std;
using namespace std::chrono;
struct Tag {};
struct NoHash {};
using Point = time_point<Tag, seconds>;
static_assert(!is_default_constructible_v<hash<duration<NoHash>>>);
static_assert(
    !is_default_constructible_v<hash<time_point<Tag, duration<NoHash>>>>);
static_assert(is_default_constructible_v<hash<Point>>);
int main() {
  unordered_set<Point> s;
  s.emplace(seconds(42));
  return s.count(Point(seconds(42))) == 1 &&
                 hash<duration<double>>{}(duration<double>(0.0)) ==
                     hash<duration<double>>{}(duration<double>(-0.0))
             ? 42
             : 1;
}
