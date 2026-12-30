/* cf-test
purpose = "Require agreement between every parameter occurrence and the result."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
int f(int x, int y) { return x + y; }
char f(char, int);
int f(char, char);
template<class T> int g(T (*p)(T, T)) { return p(40, 2); }
int main() { return g(f); }
