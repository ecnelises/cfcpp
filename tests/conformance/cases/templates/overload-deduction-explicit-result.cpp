/* cf-test
purpose = "Apply an explicit result type before deducing the parameter."
clauses = ["temp.arg.explicit", "temp.deduct.call"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
char f(char) { return 0; }
template<class R, class T> int g(R (*p)(T)) { return p(41); }
int main() { return g<int>(f); }
