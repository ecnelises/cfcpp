/* cf-test
purpose = "Exclude incompatible emplacement and assignment candidates during constraint checking."
clauses = ["flat.map.modifiers", "flat.set.modifiers"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <flat_set>
using namespace std;
struct X {};
struct Y {
  Y(int);
  Y &operator=(int) = delete;
};
template <class M>
concept Assign = requires(M &m) { m.insert_or_assign(1, 2); };
template <class M>
concept AssignHint = requires(M &m) { m.insert_or_assign(m.begin(), 1, 2); };
template <class M>
concept Emplace = requires(M &m) { m.try_emplace(1, X{}); };
template <class M>
concept EmplaceHint = requires(M &m) { m.try_emplace(m.begin(), 1, X{}); };
template <class M>
concept Pair = requires(M &m) { m.emplace(1, X{}); };
template <class M>
concept Insert = requires(M &m) { m.insert(X{}); };
static_assert(Assign<flat_map<int, int>> && !Assign<flat_map<int, Y>>);
static_assert(!AssignHint<flat_map<int, Y>>);
static_assert(!Emplace<flat_map<int, int>> &&
              !EmplaceHint<flat_map<int, int, less<>>>);
static_assert(!Pair<flat_map<int, int>> && !Insert<flat_map<int, int>>);
static_assert(!Insert<flat_set<int, less<>>>);
int main() { return 42; }
