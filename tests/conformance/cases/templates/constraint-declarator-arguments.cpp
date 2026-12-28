/* cf-test
purpose = "Preserve the parameter list of a function reference including a const reference."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T(const T &, T *);
  int f() const
    requires A<P &>
  {
    return 1;
  }
  int f() const
    requires(A<T (&)(const T &, T *)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
