/* cf-test
purpose = "Introduce a scoped enum hiding a private inherited enum."
clauses = ["dcl.enum", "class.member.lookup"]
mode = "run"
result = 42
*/
class A {
  enum class E;
};
struct B : A {
  enum class E;
};
enum class B::E { v = 42 };
int main() { return int(B::E::v); }
