/* cf-test
purpose = "Use class qualification in an in-class enum definition."
clauses = ["basic.lookup.qual", "dcl.enum"]
mode = "run"
result = 42
*/
struct S {
  enum E : int { A = 40, B = S::A + 2 };
};
int main() { return S::B; }
