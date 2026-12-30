/* cf-test
purpose = "Bind a modifiable lvalue supplied by a temporary wrapper."
clauses = ["over.built"]
mode = "run"
result = 42
*/
int n = 41;
struct C {
  operator int &() && { return n; }
};
int main() { return ++C{}; }
