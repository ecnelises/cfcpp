/* cf-test
purpose = "A nondependent type requirement cannot name a member of the incomplete specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "diagnose"
code = "E.template.incomplete"
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  void f()
    requires requires {
      typename X<int>::P; // cf-fail
    };
};
} // namespace N
int main() { return 42; }
