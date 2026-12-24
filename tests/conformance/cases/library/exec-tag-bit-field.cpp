/* cf-test
purpose = "Determine the declared type of a bit-field tag"
clauses = ["exec.snd.expos", "dcl.struct.bind"]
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
  unsigned tag : 3;
  unsigned mask : 3;
};
static_assert(std::same_as<tag_of_t<S>, unsigned>);
int main() { return 42; }
