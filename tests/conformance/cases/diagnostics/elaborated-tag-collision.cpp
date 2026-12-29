/* cf-test
purpose = "A later alias cannot replace a class introduced in a template."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.sema"
*/
namespace N {
template<class T> struct A {
  using Sig = void (*)(class IO &, T &);
};
using IO = int; // cf-fail
} // namespace N
int main() { return 42; }
