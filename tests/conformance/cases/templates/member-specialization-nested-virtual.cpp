/* cf-test
purpose = "Resolve a virtual member requested while instantiating a dependent caller."
clauses = ["temp.expl.spec", "temp.point"]
mode = "run"
result = 42
*/
template<class T> struct A { virtual int f() const; int call() const { return f(); } };
int run() { A<int> value; return value.call(); }
template<> int A<int>::f() const { return 42; }
int main() { return run(); }
