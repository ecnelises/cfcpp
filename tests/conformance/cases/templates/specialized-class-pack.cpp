/* cf-test
purpose = "A bound pack identifies exactly one specialization independent of other pack lengths."
clauses = ["temp.expl.spec", "temp.variadic"]
mode = "run"
result = 42
*/
template<class...> struct List { static int n() { return 1; } };
template<> struct List<int, long> { static int n(); };
int List<int, long>::n() { return 40; }
int main() { return List<int, long>::n() + List<int>::n() + List<>::n(); }
