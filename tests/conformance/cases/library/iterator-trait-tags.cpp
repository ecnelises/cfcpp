/* cf-test
purpose = "The contiguous category refines the input hierarchy independently of output"
clauses = ["std.iterator.tags"]
mode = "constexpr"
*/
#include <iterator>
static_assert(
    std::derived_from<std::contiguous_iterator_tag, std::input_iterator_tag>);
static_assert(
    !std::derived_from<std::forward_iterator_tag, std::output_iterator_tag>);
