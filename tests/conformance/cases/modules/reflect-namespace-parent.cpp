/* cf-test
purpose = "A namespace remains the parent of its declarations after an import."
clauses = ["meta.reflection.queries", "module.import", "basic.namespace"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/ledger.cppm"]
*/
#include <meta>
import ledger;
using namespace std::meta;
static_assert(parent_of(^^ledger_data::add) == ^^ledger_data);
static_assert(parent_of(^^ledger_data::Count) == ^^ledger_data);
static_assert(parent_of(^^ledger_data::Entry) == ^^ledger_data);
static_assert(parent_of(ledger_scope) == ^^::);
int main() { return ledger_data::add(40); }
