/* cf-test
purpose = "Read a volatile field through the declared object type"
clauses = ["dcl.fct","dcl.type.cv"]
mode = "run"
result = 42
years = [23,26]
*/
struct S {
  int x;
  int get(this volatile S &s) { return s.x; }
};
int main() {
  volatile S s{42};
  return s.get();
}
