/* cf-test
purpose = "Bind qualified variable templates in the defining module despite shadowing and a namespace alias."
clauses = ["module.interface", "basic.lookup.qual", "module.import"]
units = ["units/semantic_value_visibility.cppm"]
mode = "run"
result = 42
*/
import semantic_value_visibility;
template<class T> inline constexpr int weight = 9;
static_assert(Client::global<int>() == 42);
static_assert(Client::local<int>() == 7);
static_assert(Client::alias<char>() == 39);
int main() { return Client::alias<int>(); }
