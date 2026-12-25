/* cf-test
purpose = "A same-module query includes declarations with module linkage but excludes the provider's internal name."
clauses = ["meta.reflection.member.queries", "module.import", "basic.link", "basic.lookup.general"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/ledger.cppm", "units/ledger_impl.cppu"]
*/
import ledger;
int main() { return ledger_data::add(40); }
