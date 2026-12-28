/* cf-test
purpose = "Form an extra pointer to an aliased data member pointer."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

struct Owner {};
using P = int Owner::*;

template<class T> struct X {
  int f() const
    requires A<P *>
  {
    return 1;
  }
  int f() const
    requires(A<int Owner::**> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
