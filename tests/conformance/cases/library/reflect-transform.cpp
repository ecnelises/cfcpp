/* cf-test
purpose = "Apply pointer and cvref transformations"
clauses = ["meta.reflection.traits"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
static_assert(add_pointer(^^int) == ^^int *);
static_assert(remove_cvref(^^const int &) == ^^int);
int main() { return 42; }
