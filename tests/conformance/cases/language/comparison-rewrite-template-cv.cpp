/* cf-test
purpose = "Different cv-qualifiers on the object parameter permit rewriting."
clauses = ["over.match.oper", "basic.scope.scope"]
mode = "run"
result = 42
years = [23, 26]
*/
struct X {
  template <class T> bool operator==(T) const { return true; }
  template <class U> bool operator!=(U) { return false; }
};
int main() { return 1 == X{} ? 42 : 0; }
