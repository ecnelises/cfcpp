/* cf-test
purpose = "A packed layout requires one of the two storage order tags."
clauses = ["linalg.layout.packed.overview"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
#include <linalg>
using namespace std;
using namespace std::linalg;
using L = layout_blas_packed<upper_triangle_t, row_major_t>;
layout_blas_packed<upper_triangle_t, int> bad; // cf-fail
