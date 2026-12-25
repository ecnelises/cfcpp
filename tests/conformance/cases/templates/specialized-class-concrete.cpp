/* cf-test
purpose = "Only the argument list bound to a full specialization overrides a matching partial specialization."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class> struct X { static int n() { return 1; } };
template<class T> struct X<T*> { static int n() { return 2; } };
template<> struct X<int*> { static int n(); };
int X<int*>::n() { return 39; }
int main() { return X<int>::n() + X<long*>::n() + X<int*>::n(); }
