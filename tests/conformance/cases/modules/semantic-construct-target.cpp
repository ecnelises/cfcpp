/* cf-test
purpose = "Resolve a provider type alias, class, nested application and alias template before forming a functional conversion."
clauses = ["module.import", "expr.type.conv", "basic.lookup.qual"]
units = ["units/semantic_construct_target.cppm"]
mode = "run"
result = 42
*/
import semantic_construct_target;
static_assert(Read::count(21) == 42);
static_assert(Read::item(40) == 40);
static_assert(Read::empty<int>() == 42);
static_assert(Read::value(21) == 21);
int main() { return Read::paren(42); }
