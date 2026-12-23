/* cf-test
purpose = "Distinguish signed counting from invalid increment on bool"
clauses = ["iterator.concept.winc","iterator.concept.inc"]
mode = "constexpr"
*/
#include <iterator>
static_assert(std::weakly_incrementable<int>);
static_assert(!std::weakly_incrementable<bool>);
static_assert(std::incrementable<int *>);
