/* cf-test
purpose = "Check tagged senders with references and cv-qualification"
clauses = ["exec.snd.concepts"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
struct S {
  using sender_concept = ex::sender_tag;
};
static_assert(ex::sender<S> && ex::sender<const S &> && !ex::receiver<S>);
static_assert(!ex::sender<int>);
int main() { return 42; }
