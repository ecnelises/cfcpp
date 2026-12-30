/* cf-test
purpose = "Reject qualification by a scalar type other than an enum."
clauses = ["basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> constexpr auto get() { return T::red; } // cf-fail
int main() { return int(get<int>()); }
