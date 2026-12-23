/* cf-test
purpose = "Check the iterator pair constructor feature macro."
clauses = ["version.syn"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_adaptor_iterator_pair_constructor = 202106}
*/
#include <queue>
#include <stack>
#include <type_traits>
#include <deque>
#include <functional>
#include <utility>
#include <vector>
#include <memory>
#include <version>
static_assert(__cpp_lib_adaptor_iterator_pair_constructor >= 202106L);
int main() { return 42; }
