/* cf-test
purpose = "Take the address of an inline member template specialization"
clauses = ["temp.static", "temp.inst"]
mode = "run"
result = 42
*/
namespace NS {
struct X {};
} // namespace NS
struct A {
  template <class T> static constexpr int value = 42;
};
int main() { return *&A::value<NS::X>; }
