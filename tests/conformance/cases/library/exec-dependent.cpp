/* cf-test
purpose = "Classify a sender that needs an environment to determine its signatures"
clauses = ["exec.snd.concepts", "exec.getcomplsigs"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct D {
  using sender_concept = sender_tag;
  template <class Self, class E>
  static consteval auto get_completion_signatures() {
    return completion_signatures<set_stopped_t()>{};
  }
};
static_assert(!sender_in<D>);
static_assert(dependent_sender<D>);
static_assert(sender_in<D, env<>> && sends_stopped<D>);
int main() { return 42; }
