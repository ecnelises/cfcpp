/* cf-test
purpose = "Check access to private static member templates"
clauses = ["temp.static", "temp.inst"]
mode = "diagnose"
code = "E.member.access"
*/
namespace NS {
struct X {};
} // namespace NS
class A {
  template <class T> static constexpr int value = 42;
};
int main() {
  return A::value<NS::X>; // cf-fail
}
