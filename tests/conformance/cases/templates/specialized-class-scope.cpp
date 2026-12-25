/* cf-test
purpose = "A full class specialization supplies its own type aliases and base classes."
clauses = ["temp.expl.spec", "class.mfct"]
mode = "run"
result = 42
*/
template<class T> struct X { int other; };
template<> struct X<int> { using T = int; };
template<> struct X<long> : X<int> { T f(); };
int X<long>::f() { return 42; }
int main() { X<long>::T n = X<long>{}.f(); return n; }
