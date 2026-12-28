/* cf-test
purpose = "Add a pointer to the result of an array alias template."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> using F = T[4];

template<class T> struct X {
  int f() const
    requires A<F<T> *>
  {
    return 1;
  }
  int f() const
    requires(A<T (*)[4]> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
