/* cf-test
purpose = "Qualify a member function pointer independently of its member function cv."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

struct Owner {};
using P = void (Owner::*)() const;

template<class T> struct X {
  int f() const
    requires A<const P>
  {
    return 1;
  }
  int f() const
    requires(A<void (Owner::*const)() const> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
