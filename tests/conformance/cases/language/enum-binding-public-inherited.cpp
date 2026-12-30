/* cf-test
purpose = "Read an unscoped enumerator through a derived class."
clauses = ["class.access", "class.member.lookup"]
mode = "run"
result = 42
*/
struct A {
public:
  enum E { v = 42 };
};
struct B : A {};
int main() { return B::v; }
