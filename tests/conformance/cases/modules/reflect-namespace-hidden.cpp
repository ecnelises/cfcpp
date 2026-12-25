/* cf-test
purpose = "Receiving a namespace reflection through a private import does not import the provider's members."
clauses = ["module.import", "meta.reflection.member.queries", "basic.lookup.general"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/ledger.cppm", "units/ledger_hidden.cppm"]
*/
#include <meta>
import ledger_hidden;
using namespace std::meta;
static_assert(scope_only == ^^ledger_data);
static_assert(members_of(scope_only, access_context::unchecked()).size() == 1);
int main() { return ledger_data::read(); }
