/* cf-test
purpose = "Reject a nonconstant sequence length."
clauses = ["intseq.make", "temp.arg.nontype"]
mode = "diagnose"
code = "E.constexpr"
*/
#include <utility>
#include <type_traits>
int n;
using I = std::make_integer_sequence<int, n>; // cf-fail
int main() { return I::size(); }
