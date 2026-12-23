/* cf-test
purpose = "Exclude two integers from stack pair construction."
clauses = ["container.adaptors.general","stack.cons"]
mode = "diagnose"
code = "E.overload.none"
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
int main() { std::stack<int> s(1, 2); } // cf-fail
