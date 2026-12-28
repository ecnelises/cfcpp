/* cf-test
purpose = "Reference extraction checks the variable's constant usability or active evaluation lifetime and preserves identity across safe nested qualifications."
clauses = ["meta.reflection.extract", "conv.qual", "expr.const.init", "meta.reflection.exception"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
int value = 42;
const int stable = 23;
constexpr int *p = &value;
constinit int frozen = 2;
int &alias = value;
template<class T> consteval bool rejected(info item) {
  try {
    (void)extract<T>(item);
    return false;
  } catch (const exception &) { return true; }
}
static_assert(rejected<int &>(^^value));
static_assert(rejected<const int &>(^^frozen));
static_assert(!rejected<const int &>(^^stable));
static_assert(&extract<const int &>(^^stable) == &stable);
static_assert(&extract<int &>(^^alias) == &value);
static_assert(&extract<int &>(reflect_object(value)) == &value);
static_assert(&extract<const int *const &>(^^p) == &p);
consteval int during() {
  int local = 17;
  extract<int &>(^^local) += 25;
  return local;
}
static_assert(during() == 42);
int main() { return extract<int &>(^^alias); }
