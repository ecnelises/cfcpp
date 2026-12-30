/* cf-test
purpose = "Postfix increment returns the old pointer."
clauses = ["over.built"]
mode = "run"
result = 42
*/
struct C {
  int *p;
  operator int *&() { return p; }
};
int main() {
  int n[] = {40, 2};
  C c{n};
  int a = *c++;
  return a + *c.p;
}
