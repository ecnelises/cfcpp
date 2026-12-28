/* cf-test
purpose = "Distinguish the same fixed array bounds in reverse order."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

using P = int[2][3];

template<class T> struct X {
  int f() const
    requires A<P &>
  {
    return 1;
  }
  int f() const
    requires(A<int (&)[3][2]> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f(); // cf-fail
}
