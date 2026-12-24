/* cf-test
purpose = "Complete on the starting scheduler without a transfer"
clauses = ["exec.affine"]
mode = "run"
result = 42
years = [26]
*/
#include <execution>
#include <tuple>

namespace ex = std::execution;
using namespace ex;
using std::this_thread::sync_wait;
int main() { return std::get<0>(*sync_wait(just(42) | affine)); }
