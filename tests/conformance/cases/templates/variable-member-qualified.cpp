/* cf-test
purpose = "Instantiate a static member with a qualified argument"
clauses = ["temp.static", "temp.inst"]
mode = "run"
result = 42
*/
namespace NS {
struct X {};
} // namespace NS
struct A {
  template <class U> static constexpr int size = sizeof(U);
};
static_assert(A::size<NS::X> == 1);
int main() { return 42; }
