/* cf-test
purpose = "Advertise sequential range folds in the version header."
clauses = ["alg.fold"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ranges_fold = 202207}
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <optional>
#include <version>
static_assert(__cpp_lib_ranges_fold == 202207L);
int main() { return 42; }
