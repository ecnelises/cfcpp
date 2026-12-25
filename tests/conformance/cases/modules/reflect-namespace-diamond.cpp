/* cf-test
purpose = "An exported member imported by two paths occurs only once in the namespace member list."
clauses = ["module.import", "meta.reflection.member.queries", "basic.lookup.general"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/ledger.cppm", "units/ledger_extension.cppm", "units/ledger_peer.cppm"]
*/
#include <meta>
import ledger_extension;
import ledger_peer;
using namespace std::meta;
static_assert(members_of(ledger_scope, access_context::current()).size() == 7);
int main() { return ledger_data::twice(20 + ledger_data::peer()); }
