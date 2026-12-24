/* cf-test
purpose = "Exclude a sender without signatures in a supplied environment"
clauses = ["exec.snd.concepts"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct U {
  using sender_concept = sender_tag;
};
static_assert(sender<U> && !sender_in<U, env<>>);
int main() { return 42; }
