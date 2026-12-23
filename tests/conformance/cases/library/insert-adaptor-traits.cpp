/* cf-test
purpose = "Form output iterators with output-only traits and positional postincrement"
clauses = ["insert.iterators","iterator.concept.output"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <vector>
using V = std::vector<int>;
using I = std::insert_iterator<V>;
using B = std::back_insert_iterator<V>;
static_assert(std::output_iterator<I, int> && std::output_iterator<B, int>);
static_assert(!std::input_iterator<I>);
static_assert(std::same_as<std::iter_difference_t<I>, std::ptrdiff_t>);
static_assert(std::same_as<typename std::iterator_traits<B>::value_type, void>);
static_assert(std::same_as<decltype(std::declval<I &>()++), I &>);
int main() { return 42; }
