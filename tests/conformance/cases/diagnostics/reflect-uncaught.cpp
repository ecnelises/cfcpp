/* cf-test
purpose = "An uncaught query failure invalidates a constant initializer"
clauses = ["meta.reflection.exception", "meta.reflection.names"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto id = identifier_of(^^int); // cf-fail

int main() { return 42; }
