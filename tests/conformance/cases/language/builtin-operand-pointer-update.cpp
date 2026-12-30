/* cf-test
purpose = "Prefix increment modifies a referenced object pointer."
clauses = ["over.built"]
mode = "run"
result = 42
*/
struct C {
  int *p;
  operator int *&() { return p; }
};
int main() {
  int n[] = {0, 42};
  C c{n};
  return *++c;
}
