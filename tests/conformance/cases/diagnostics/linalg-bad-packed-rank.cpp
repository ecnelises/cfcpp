/* cf-test
purpose = "A packed layout requires rank two."
clauses = ["linalg.layout.packed.overview"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
using L = layout_blas_packed<upper_triangle_t, row_major_t>;
L::mapping<extents<int, 4>> bad; // cf-fail
