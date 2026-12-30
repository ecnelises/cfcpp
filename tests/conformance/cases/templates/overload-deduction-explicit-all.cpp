/* cf-test
purpose = "Supply the complete target before overload selection."
clauses = ["temp.arg.explicit", "over.over"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
char f(char) { return 0; }
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g<int>(f); }
