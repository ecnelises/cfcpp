/* cf-test
purpose = "Qualify through both the class and the enum."
clauses = ["basic.lookup.qual", "dcl.enum"]
mode = "run"
result = 42
*/
struct S {
  enum E : int { A = 40, B = S::E::A + 2 };
};
int main() { return S::B; }
