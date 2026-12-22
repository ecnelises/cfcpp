/* cf-test
purpose = "Syntactic relation requirements test all four pairs of operand types"
clauses = ["concept.relation","concept.equiv","concept.strictweakorder"]
mode = "constexpr"
*/
#include <concepts>
struct Less {
  bool operator()(int a, int b) const { return a < b; }
};
struct Eq {
  bool operator()(int a, int b) const { return a == b; }
};
static_assert(std::relation<Eq, int, short> &&
              std::equivalence_relation<Eq, int, int> &&
              std::strict_weak_order<Less, short, short>);
