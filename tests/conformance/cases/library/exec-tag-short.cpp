/* cf-test
purpose = "Reject a sender without room for both tag and data"
clauses = ["exec.snd.expos"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
template <class T>
concept Tagged = requires { typename ex::tag_of_t<T>; };
struct Tag {};
struct S {
  using sender_concept = sender_tag;
  Tag tag;
};
static_assert(!Tagged<S>);
int main() { return 42; }
