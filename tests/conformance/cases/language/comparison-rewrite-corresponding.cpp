/* cf-test
purpose = "An inequality with different parameter types leaves rewriting enabled."
clauses = ["over.match.oper", "over.match.best"]
mode = "run"
result = 42
*/
struct X {};
bool operator==(X, int) { return true; }
bool operator!=(X, long) { return true; }
int main() { return 3 == X{} && !(X{} != 3) ? 42 : 1; }
