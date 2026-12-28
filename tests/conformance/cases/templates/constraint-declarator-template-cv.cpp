/* cf-test
purpose = "Apply cv to the result of a function pointer alias template."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> using F = T (*)(T);

template<class T> struct X {
  int f() const
    requires A<const F<T>>
  {
    return 1;
  }
  int f() const
    requires(A<T (*const)(T)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
