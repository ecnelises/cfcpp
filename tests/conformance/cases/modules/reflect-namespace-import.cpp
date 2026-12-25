/* cf-test
purpose = "Enumerate exported variables, aliases, functions and types in the importing translation unit."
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
consteval bool exported() {
  auto members = members_of(^^ledger_data, access_context::current());
  int kinds = 0;
  for (auto item : members) {
    if (item == ^^ledger_data::value) kinds |= 1;
    if (item == ^^ledger_data::Count) kinds |= 2;
    if (item == ^^ledger_data::Entry) kinds |= 4;
    if (item == ^^ledger_data::add) kinds |= 8;
  }
  return members.size() == 4 && kinds == 15;
}
static_assert(exported());
int main() { return ledger_data::add(ledger_data::value); }
