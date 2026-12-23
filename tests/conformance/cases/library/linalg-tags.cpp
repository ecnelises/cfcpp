/* cf-test
purpose = "Expose the three pairs of storage, triangle and diagonal tag objects."
clauses = ["linalg.tags.order", "linalg.tags.triangle", "linalg.tags.diagonal"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
static_assert(is_same_v<decltype(row_major), const row_major_t>);
static_assert(is_same_v<decltype(column_major), const column_major_t>);
static_assert(is_same_v<decltype(lower_triangle), const lower_triangle_t>);
static_assert(is_same_v<decltype(upper_triangle), const upper_triangle_t>);
static_assert(is_same_v<decltype(implicit_unit_diagonal),
                        const implicit_unit_diagonal_t>);
static_assert(
    is_same_v<decltype(explicit_diagonal), const explicit_diagonal_t>);
int main() { return 42; }
