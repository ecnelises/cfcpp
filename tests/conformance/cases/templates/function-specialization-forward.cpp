/* cf-test
purpose = "Retain a declared specialization when the primary is defined and the specialization body follows later"
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int f(T);
template<> int f<int>(int);
int use() { return f(42); }
template<class U> int f(U) { return 0; }
template<> int f<int>(int i) { return i; }
int main() { return use(); }
