/* cf-test
purpose = "The empty argument list can identify a specialization of a variadic primary."
clauses = ["temp.expl.spec", "temp.variadic"]
mode = "run"
result = 42
*/
template<class...> struct List { static int n() { return 1; } };
template<> struct List<> { static int n() { return 41; } };
int main() { return List<>::n() + List<int>::n(); }
