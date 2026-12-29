/* cf-test
purpose = "The first visible declaration cannot replace an earlier friend constraint."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class T>
    requires(sizeof(T) == 4)
  friend class F;
};
template<class U> // cf-fail
  requires(sizeof(U) > 2)
class F {};
int main() { return 42; }
