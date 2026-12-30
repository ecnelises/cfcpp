/* cf-test
purpose = "Substitute an explicit result into a callback alias before matching."
clauses = ["temp.arg.explicit"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
char f(char n) { return 0; }
template<class X, class Y> using Pair = X (*)(Y);
template<class R, class T> int g(Pair<R, T> p) { return p(41); }
int main() { return g<int>(f); }
