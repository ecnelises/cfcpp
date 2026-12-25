/* cf-test
purpose = "A concrete int parameter is more specific than a function parameter pack."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class R, class... As> int f(R(*)(As...)) { return 1; }
template<class R> int f(R(*)(int)) { return 42; }
int g(int x) { return x; }
int main() { return f(g); }
