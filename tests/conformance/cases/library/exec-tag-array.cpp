/* cf-test
purpose = "Decay an array tag into a qualified pointer"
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
  int a[2];
  int n;
};
static_assert(std::same_as<tag_of_t<const S &>, const int *>);
int main() { return 42; }
