/* cf-test
purpose = "Locate an opaque enumeration in a nested member class."
clauses = ["dcl.enum", "class.nest"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  struct B {
    enum E : int;
  };
};
} // namespace N
enum N::A::B::E : int { v = 42 };
int main() { return N::A::B::v; }
