/* cf-test
purpose = "Substituting earlier arguments into a primary class template cannot alter lookup for a later argument of its explicit specialization."
clauses = ["temp.spec", "temp.expl.spec", "temp.arg.type"]
mode = "run"
result = 42
*/
using T = long;
template<class T, class U> struct S { int n = 1; };
template<> struct S<int, T> { int n = 41; };
int main() { return S<int, long>{}.n + S<int, int>{}.n; }
