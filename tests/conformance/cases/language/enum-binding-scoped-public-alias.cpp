/* cf-test
purpose = "Refer to a private scoped enum through its public alias."
clauses = ["class.access", "dcl.typedef"]
mode = "run"
result = 42
*/
struct A {
private:
  enum class E { v = 42 };

public:
  using Alias = E;
};
int main() { return int(A::Alias::v); }
