/* cf-test
purpose = "Expose the linear algebra feature-test value in its own header."
clauses = ["linalg.syn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <linalg>
static_assert(__cpp_lib_linalg == 202511L);
int main() { return 42; }
