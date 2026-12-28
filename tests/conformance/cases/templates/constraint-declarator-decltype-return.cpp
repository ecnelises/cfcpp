/* cf-test
purpose = "Keep decltype parentheses separate from the following function parameter list."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = decltype(T{})(T);
  int f() const
    requires A<P *>
  {
    return 1;
  }
  int f() const
    requires(A<decltype(T{}) (*)(T)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
