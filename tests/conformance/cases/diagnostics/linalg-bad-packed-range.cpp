/* cf-test
purpose = "Even the undivided triangular product must be representable."
clauses = ["linalg.layout.packed.overview"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
using L = layout_blas_packed<upper_triangle_t, row_major_t>;
L::mapping<extents<signed char, 12, 12>> bad; // cf-fail
