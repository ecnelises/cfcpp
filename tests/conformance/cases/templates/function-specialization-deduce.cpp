/* cf-test
purpose = "Deduce a specialization with no explicit argument list and one with a trailing argument left unspecified"
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "run"
result = 42
*/
template<class T> int twice(T) { return 0; }
template<> int twice(int i) { return i + i; }
template<class T, class U> int pair_value(T, U) { return 0; }
template<> int pair_value<char>(char, long n) { return n; }
int main() { return twice(20) + pair_value('a', 2L) + twice('a'); }
