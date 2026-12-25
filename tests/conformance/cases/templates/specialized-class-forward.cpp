/* cf-test
purpose = "Equivalent type spellings complete the same previously declared class specialization."
clauses = ["temp.expl.spec", "temp.arg"]
mode = "run"
result = 42
*/
template<class T> struct Record { T unrelated; };
template<> struct Record<int>;
using Forward = Record<int>;
template<> struct Record<signed int> { int n; };
int main() { Forward v{42}; return v.n; }
