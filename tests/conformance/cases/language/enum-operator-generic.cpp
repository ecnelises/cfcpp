/* cf-test
purpose = "Prefer a built-in enum comparison over an otherwise equivalent function template specialization."
clauses = ["over.match.oper", "over.built", "over.match.best"]
mode = "run"
result = 42
*/
enum class E { a, b };
template <class T> bool operator==(T, T) { return false; }
int main() { return E::a == E::a ? 42 : 1; }
