/* cf-test
purpose = "A reverse iterator over pointers is random-access but not contiguous"
clauses = ["reverse.iterator","iterator.concept.random.access"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
using R = std::reverse_iterator<int *>;
static_assert(std::random_access_iterator<R>);
static_assert(!std::contiguous_iterator<R>);
static_assert(std::same_as<R::reference, int &>);
int main() { return 42; }
