/* cf-test
purpose = "Let a later argument determine the target of a mixed set."
clauses = ["temp.deduct.type", "over.over"]
mode = "run"
result = 42
*/
template<class T> T f(T x) { return x + 1; }
char f(char);
template<class T> int g(T (*p)(T), T v) { return p(v); }
int main() { return g(f, 41); }
