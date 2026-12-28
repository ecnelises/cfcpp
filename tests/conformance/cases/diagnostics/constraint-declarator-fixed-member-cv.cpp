/* cf-test
purpose = "Preserve the implicit object qualification of a fixed member function pointer."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

struct Owner {};
using P = void (Owner::*)() const;

template<class T> struct X {
  int f() const
    requires A<P>
  {
    return 1;
  }
  int f() const
    requires(A<void (Owner::*)()> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
