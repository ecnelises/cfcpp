/* cf-test
purpose = "Decay a tag held by reference"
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
  const Tag &a;
  int n;
};
static_assert(std::same_as<tag_of_t<S &>, Tag>);
int main() { return 42; }
