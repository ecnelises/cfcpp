/* cf-test
purpose = "Apply two explicit parameters before deducing a third."
clauses = ["temp.arg.explicit"]
mode = "run"
result = 42
*/
int f(int x, int y) { return x + y; }
int f(char, float);
char f(int, long);
template<class R, class A, class T> int g(R (*p)(A, T)) { return p(40, 2); }
int main() { return g<int, int>(f); }
