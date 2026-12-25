/* cf-test
purpose = "Enumerating the namespace cannot make an unexported function visible to direct reflection."
clauses = ["module.import", "meta.reflection.member.queries", "basic.lookup.general", "expr.reflect"]
mode = "diagnose"
code = "E.reflect.name"
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/ledger.cppm"]
*/
#include <meta>
import ledger;
using namespace std::meta;
static_assert(members_of(ledger_scope, access_context::current()).size() == 4);
auto hidden = ^^ledger_data::helper; // cf-fail
