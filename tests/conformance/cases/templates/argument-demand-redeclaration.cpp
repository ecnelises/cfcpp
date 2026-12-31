/* cf-test
purpose = "A redeclared function shares the checked initializer and evaluates it once per omitted argument."
clauses = ["temp.inst", "dcl.fct.default", "expr.call"]
mode = "run"
result = 42
*/
int calls;
template<class T> int read() { ++calls; return T::value; }
struct Forward;
int run(int value = read<Forward>());
int run(int n) { return n; }
struct Forward { static constexpr int value = 20; };
int main() { int a = run(); int b = run(); return a+b+calls; }
