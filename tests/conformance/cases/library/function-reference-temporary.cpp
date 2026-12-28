/* cf-test
purpose = "Binding a function reference through a permitted noexcept adjustment never creates a temporary."
clauses = ["meta.unary.prop", "dcl.init.ref", "conv.fctptr"]
years = [23,26]
mode = "run"
result = 42
*/
#include <type_traits>
using Plain = int(int);
using Safe = int(int) noexcept;
struct Lookup { operator Safe &() const; };
static_assert(!std::reference_constructs_from_temporary_v<Plain &, Safe &>);
static_assert(!std::reference_converts_from_temporary_v<Plain &&, Safe &>);
static_assert(!std::reference_constructs_from_temporary_v<Plain &, Lookup>);
static_assert(!std::reference_converts_from_temporary_v<Plain &, Lookup>);
int main() { return 42; }
