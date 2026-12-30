/* cf-test
purpose = "Refer to the enumerator of a private enum through its public alias."
clauses = ["class.access", "dcl.typedef"]
mode = "run"
result = 42
*/
struct A {
private:
  enum E { v = 42 };

public:
  using Alias = E;
};
int main() { return A::Alias::v; }
