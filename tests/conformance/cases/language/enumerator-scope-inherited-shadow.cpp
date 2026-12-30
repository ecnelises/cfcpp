/* cf-test
purpose = "Hide a base enumerator after defining a new member."
clauses = ["basic.lookup.qual", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Parent {
  enum { A = 40 };
};
struct Child : Parent {
  enum { A = Parent::A, B = Child::A + 2 };
};
int main() { return Child::B; }
