/* cf-test
purpose = "Match a template specialization after applying a default."
clauses = ["temp.deduct.type", "temp.param", "over.over"]
mode = "run"
result = 42
*/
template<class T> T f(T x) { return x + 1; }
char f(char);
template<class T = int> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); }
