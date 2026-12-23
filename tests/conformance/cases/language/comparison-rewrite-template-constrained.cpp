/* cf-test
purpose = "The same template arguments may satisfy distinct comparison constraints."
clauses = ["over.match.oper", "basic.scope.scope"]
mode = "run"
result = 42
years = [23, 26]
*/
struct X {};
template <class T>
  requires(sizeof(T) > 0)
bool operator==(X, T) {
  return true;
}
template <class U>
  requires(sizeof(U) > 1)
bool operator!=(X, U) {
  return false;
}
int main() { return 1 == X{} ? 42 : 0; }
