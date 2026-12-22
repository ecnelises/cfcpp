/* cf-test
purpose = "Generated integer sequences are zero-based in the specified integral type and have the requested size."
clauses = ["intseq.intseq","intseq.make"]
mode = "constexpr"
*/
#include <utility>
#include <type_traits>
using S = std::make_integer_sequence<short, 5>;
static_assert(std::is_same_v<S, std::integer_sequence<short, 0, 1, 2, 3, 4>>);
static_assert(std::make_index_sequence<128>::size() == 128);
static_assert(std::index_sequence_for<>::size() == 0);
static_assert(std::is_same_v<std::index_sequence_for<int, char>, std::index_sequence<0, 1>>);
