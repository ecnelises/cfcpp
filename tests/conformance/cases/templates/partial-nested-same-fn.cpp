/* cf-test
purpose = "Two function pointer patterns sharing argument types are more specialized than independent packs."
clauses = ["temp.deduct.partial", "temp.deduct.type"]
mode = "run"
result = 42
*/
template<class R, class... A> int f(R(*)(A...), R(*)(A...)) { return 42; }
template<class R, class... X, class... Y> int f(R(*)(X...), R(*)(Y...)) { return 1; }
int g(int n) { return n; }
int main() { return f(g, g); }
