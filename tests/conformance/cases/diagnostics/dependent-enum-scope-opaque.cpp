/* cf-test
purpose = "Reject lookup before the enumerator list is available."
clauses = ["basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
enum class C : unsigned;
template<class T> constexpr auto get() { return T::red; } // cf-fail
int main() { return int(get<C>()); }
