/* cf-test
purpose = "Bind multiple trailing children and decay the tag"
clauses = ["exec.snd.expos"]
mode = "run"
result = 42
years = [26]
*/
#include <concepts>
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct Tag {};
struct S {
  using sender_concept = sender_tag;
  Tag a;
  int n;
  double x;
  int y;
};
static_assert(std::same_as<tag_of_t<const S &>, Tag> &&
              std::same_as<tag_of_t<S &&>, Tag>);
int main() { return 42; }
