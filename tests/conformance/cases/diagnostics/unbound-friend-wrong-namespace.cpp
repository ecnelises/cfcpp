/* cf-test
purpose = "An unrelated primary with the same spelling in another namespace does not inherit access."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
namespace N {
template<class> struct F;
};
class A {
  template<class> friend struct F;
  int x = 42;
};
namespace N {
template<class U> struct F {
  int f() {
    return A{}.x; // cf-fail
  }
};
} // namespace N
int main() { return N::F<char>{}.f(); }
