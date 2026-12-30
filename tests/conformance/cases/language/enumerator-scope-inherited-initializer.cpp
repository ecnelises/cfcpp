/* cf-test
purpose = "Look up a base enumerator before the derived declaration takes effect."
clauses = ["basic.lookup.qual", "basic.scope.pdecl"]
mode = "run"
result = 42
*/
struct Parent {
  enum { A = 40 };
};
struct Child : Parent {
  enum { A = Child::A + 2 };
};
int main() { return Child::A; }
