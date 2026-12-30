/* cf-test
purpose = "Reject a length outside the range of the selected integer type."
clauses = ["intseq.make", "temp.arg.nontype"]
mode = "diagnose"
code = "E.init.narrowing"
*/
#include <utility>
#include <type_traits>
using I = std::make_integer_sequence<signed char, 256>; // cf-fail
int main() { return I::size(); }
