/* cf-test
purpose = "Exclude senders with an anonymous union"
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
struct S {
  using sender_concept = sender_tag;
  Tag a;
  union {
    int n;
    int v;
  };
};
static_assert(!Tagged<S>);
int main() { return 42; }
