/* cf-test
purpose = "Deduce the result of an invocation from a reflection range"
clauses = ["meta.reflection.traits"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
using F = int(float);
static_assert(is_invocable_type(^^F, {^^double}));
static_assert(invoke_result(^^F, {^^int}) == ^^int);
int main() { return 42; }
