/* cf-test
purpose = "Reject an invalid completion signature result in a constraint"
clauses = ["exec.getcomplsigs"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>

namespace ex = std::execution;
using namespace ex;
struct F {
  using sender_concept = sender_tag;
  template <class Self> static consteval int get_completion_signatures() {
    return 1;
  }
};
static_assert(!sender_in<F>);
int main() { return 42; }
