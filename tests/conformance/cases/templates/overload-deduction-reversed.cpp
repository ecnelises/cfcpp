/* cf-test
purpose = "Recover from a conflicting parameter in the first trial before trying the next function."
clauses = ["temp.deduct.call"]
mode = "run"
result = 42
*/
int f(char) { return 0; }
int f(int x) { return x + 1; }
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); }
