/* cf-test
purpose = "A packed layout can only represent a square matrix."
clauses = ["linalg.layout.packed.overview"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
using L = layout_blas_packed<upper_triangle_t, row_major_t>;
L::mapping<extents<int, 2, 3>> bad; // cf-fail
