/* cf-test
purpose = "Query the namespace at the use of a saved reflection without exposing earlier private bindings."
clauses = ["module.import", "meta.reflection.member.queries", "basic.lookup.general"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/ledger.cppm"]
*/
#include <meta>
import ledger;
using namespace std::meta;
static_assert(ledger_scope == ^^ledger_data);
static_assert(count_alias == ^^ledger_data::Count);
static_assert(members_of(ledger_scope, access_context::unchecked()).size() == 4);
int main() { typename [:count_alias:] x = 40; return ledger_data::add(x); }
