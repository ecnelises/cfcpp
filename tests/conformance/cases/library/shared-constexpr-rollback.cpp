/* cf-test
purpose = "Destroy the initialized prefix backwards when a copy throws in the second row."
clauses = ["expr.const", "util.smartptr.shared.create", "except.ctor"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <memory>
struct Trace {
  int created = 0, destroyed = 0;
};
struct Entry {
  Trace *trace;
  int n;
  constexpr Entry(Trace &t) : trace(&t), n(0) {}
  constexpr Entry(const Entry &other)
      : trace(other.trace), n(++trace->created) {
    if (n == 5)
      throw 11;
  }
  constexpr ~Entry() {
    if (n)
      trace->destroyed = 10 * trace->destroyed + n;
  }
};
constexpr int f() {
  Trace t;
  Entry row[3] = {t, t, t};
  try {
    auto p = std::make_shared<Entry[][3]>(4, row);
  } catch (int e) {
    return e == 11 && t.created == 5 && t.destroyed == 4321 ? 42 : 1;
  }
  return 2;
}
static_assert(f() == 42);
int main() { return f(); }
