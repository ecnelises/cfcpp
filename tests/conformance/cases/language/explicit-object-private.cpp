/* cf-test
purpose = "Access a private field through a deduced parameter of the defining class"
clauses = ["dcl.fct","class.access"]
mode = "run"
result = 42
years = [23,26]
*/
class S {
  int x = 42;

public:
  int get(this const auto &s) { return s.x; }
};
int main() {
  S a;
  return a.get();
}
