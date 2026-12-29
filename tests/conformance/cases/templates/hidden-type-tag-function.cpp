/* cf-test
purpose = "The class key locates a type hidden by a namespace function."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
struct M {
  int a;
};
void M() {}
struct X {
  struct M b;
};
int main() { return X{{42}}.b.a; }
