/* cf-test
purpose = "The return types of comparison templates participate in correspondence."
clauses = ["over.match.oper", "basic.scope.scope"]
mode = "run"
result = 42
years = [23, 26]
*/
struct X {};
template <class T> bool operator==(X, T) { return true; }
template <class U> int operator!=(X, U) { return 0; }
int main() { return 1 == X{} ? 42 : 0; }
