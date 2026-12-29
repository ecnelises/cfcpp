/* cf-test
purpose = "Avoid leaking a tag outside its declaring namespace."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.lookup.type"
*/
namespace N {
template<class T> struct A {
  using Sig = void (*)(class IO &, T &);
};
} // namespace N
IO *p; // cf-fail
int main() { return 42; }
