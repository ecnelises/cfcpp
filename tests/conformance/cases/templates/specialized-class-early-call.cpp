/* cf-test
purpose = "A use between a full class definition and an ordinary member definition retains the declared member."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct X;
template<> struct X<int> { int f(); };
int call() { return X<int>{}.f(); }
int X<int>::f() { return 42; }
int main() { return call(); }
