/* cf-test
purpose = "A visible function hides an ordinary class name."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct M {
  int a;
};
void M() {}
struct X {
  M b; // cf-fail
};
int main() { return X{{42}}.b.a; }
