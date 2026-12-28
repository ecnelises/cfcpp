/* cf-test
purpose = "Keep decltype parentheses separate from the following array bound."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = decltype(T{})[3];
  int f() const
    requires A<P *>
  {
    return 1;
  }
  int f() const
    requires(A<decltype(T{}) (*)[3]> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
