/* cf-test
purpose = "Merge a namespace extension with a re-exported provider for member reflection."
clauses = ["module.import", "meta.reflection.member.queries", "basic.lookup.general", "basic.namespace"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/ledger.cppm", "units/ledger_extension.cppm"]
*/
#include <meta>
import ledger_extension;
using namespace std::meta;
static_assert(members_of(^^ledger_data, access_context::current()).size() == 6);
static_assert(parent_of(^^ledger_data::twice) == ledger_scope);
int main() { return ledger_data::twice(21); }
