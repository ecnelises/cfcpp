/* cf-test
purpose = "Replay a semantic range-for with endpoint functions in the importer's associated namespace."
clauses = ["module.interface", "stmt.ranged", "basic.lookup.argdep", "temp.dep.candidate"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_range_for.cppm"]
*/
import semantic_range_for;

namespace local {
enum class Choice { pair };
struct Handle {};
constexpr int values[] = {8, 13};
constexpr const int *begin(Choice) { return values; }
constexpr const int *end(Choice) { return values + 2; }
constexpr const int *begin(Handle *const &) { return values; }
constexpr const int *end(Handle *const &) { return values + 2; }
}

constexpr int read() {
  local::Handle *handle = nullptr;
  return sum_range(local::Choice::pair) + sum_range(handle);
}

static_assert(read() == 42);
int main() { return read(); }
