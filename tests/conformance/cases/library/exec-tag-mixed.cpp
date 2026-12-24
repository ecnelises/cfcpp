/* cf-test
purpose = "Exclude members split between a base and a derived class"
clauses = ["exec.snd.expos", "dcl.struct.bind"]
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
struct Base {
  Tag tag;
};
struct S : Base {
  using sender_concept = sender_tag;
  int n;
};
static_assert(!Tagged<S>);
int main() { return 42; }
