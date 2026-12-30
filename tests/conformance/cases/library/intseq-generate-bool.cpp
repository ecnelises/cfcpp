/* cf-test
purpose = "A true bool length yields one false element."
clauses = ["intseq.make", "intseq.intseq"]
mode = "run"
result = 42
*/
#include <utility>
#include <type_traits>
using List = std::make_integer_sequence<bool, true>;
static_assert(std::is_same_v<List, std::integer_sequence<bool, false>>);
int main() { return 41 + List::size(); }
