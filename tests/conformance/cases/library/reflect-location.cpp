/* cf-test
purpose = "A source location names the reflected declaration"
clauses = ["meta.reflection.names"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;

#line 170
struct X {};
static_assert(source_location_of(^^X).line() == 170);
int main() { return 42; }
