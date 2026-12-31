/* cf-test
purpose = "Require an enclosing namespace for the specialization."
clauses = ["temp.spec", "dcl.meaning"]
mode = "diagnose"
code = "E.template.scope"
*/
namespace N {
struct A {
  template<class> static constexpr int n = 0;
};
} // namespace N
namespace Other {
template<class T> constexpr int N::A::n<T *> = 42; // cf-fail
}
int main() { return 42; }
