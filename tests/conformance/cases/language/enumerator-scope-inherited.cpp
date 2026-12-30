/* cf-test
purpose = "Use the completed enumerator from a derived class."
clauses = ["basic.lookup.qual", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Base {
  enum E : int { A = 40, B = Base::A + 2 };
};
struct D : Base {};
int main() { return D::B; }
