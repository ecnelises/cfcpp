/* cf-test
purpose = "Accept a globally qualified destructor in a namespace."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  ~A();
};
struct B {
  friend ::N::A::~A();
};
} // namespace N
int main() { return 42; }
