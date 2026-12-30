/* cf-test
purpose = "Deduce through a function reference alias."
clauses = ["temp.deduct.type", "temp.alias"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> using P = T (&)(T);
template<class T> int g(P<T> p) { return p(41); }
int main() { return g(f); }
