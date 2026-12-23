/* cf-test
purpose = "Provide random access and allow non-contiguous storage."
clauses = ["deque.overview","iterator.concept.random.access"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
#include <iterator>
using D = std::deque<int>;
static_assert(std::random_access_iterator<D::iterator>);
static_assert(std::random_access_iterator<D::const_iterator>);
static_assert(std::convertible_to<D::iterator, D::const_iterator>);
static_assert(!std::convertible_to<D::const_iterator, D::iterator>);
int main() { return 42; }
