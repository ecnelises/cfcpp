/* cf-test
purpose = "An invalid default affects a substitution probe only when the argument is omitted."
clauses = ["meta.reflection.substitute", "temp.arg", "temp.param", "dcl.ref"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, class U = T &> struct Store { U value; };
static_assert(!can_substitute(^^Store, {^^void}));
static_assert(can_substitute(^^Store, {^^void, ^^int}));
using Valid = [:substitute(^^Store, {^^void, ^^int}):];
int main() { return Valid{42}.value; }
