/* cf-test
purpose = "Semantic modules support delegating constexpr constructors (including forward delegation, template-id syntax, braced delegation, and base classes) in class templates."
clauses = ["module.interface", "class.base.init"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_delegating_ctor.cppm"]
*/
import semantic_delegating_ctor;

static_assert(Pair<int>{}.sum() == 42);
static_assert(Pair<int>{5}.sum() == 32);
static_assert(Pair<int>{20, 22}.sum() == 42);
static_assert(TaggedPair<int>{}.total() == 42);

int main() {
  Pair<int> p;
  TaggedPair<int> tp;
  bool ok = Pair<int>{5}.sum() == 32 && tp.total() == 42;
  return ok ? p.sum() : 1;
}
