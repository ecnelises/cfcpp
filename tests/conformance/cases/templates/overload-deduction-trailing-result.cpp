/* cf-test
purpose = "Deduce a callback declared with a trailing return type."
clauses = ["temp.deduct.call", "dcl.fct"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) { return 0; }
template<class T> int g(auto (*p)(T)->T) { return p(41); }
int main() { return g(f); }
