/* cf-test
purpose = "Support C++26 splices in using enum declarations, using-directives, and namespace aliases (including qualified splice suffixes and class/block/namespace scopes)."
clauses = ["enum.udecl", "namespace.udir", "namespace.alias", "basic.splice"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>

enum class Color { A = 5, B = 6 };

template <class T> using EnumAlias = Color;

namespace NS {
constexpr int base = 7;
enum class Tag { X = 4 };
namespace Sub {
constexpr int extra = 3;
}
} // namespace NS

namespace AliasNS = [:^^NS:];
namespace AliasSub = [:^^NS:]::Sub;
namespace GlobalAlias = [:^^:: :];

namespace UseDir {
using namespace [:^^NS:];
constexpr int val = base; // 7
} // namespace UseDir

namespace UseSub {
using namespace [:^^NS:]::Sub;
constexpr int val = extra; // 3
} // namespace UseSub

struct Holder {
  using enum [:^^Color:];
  using enum [:^^NS:]::Tag;
  static constexpr int sum = int(A) + int(B) + int(X); // 5 + 6 + 4 = 15
};

constexpr int check_all() {
  using enum typename [:^^Color:];
  using enum [:^^EnumAlias:]<int>;
  namespace LocalNS = [:^^NS:];
  using namespace [:^^NS:]::Sub;
  return int(A) + LocalNS::base + AliasNS::base + AliasSub::extra +
         UseDir::val + UseSub::val + Holder::sum - 5;
}

// 5 + 7 + 7 + 3 + 7 + 3 + 15 - 5 = 42
static_assert(check_all() == 42);
static_assert(GlobalAlias::UseDir::val == 7);

int main() { return check_all(); }
