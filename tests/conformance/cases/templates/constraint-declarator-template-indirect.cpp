/* cf-test
purpose = "Substitute a pointer argument into an alias template for an array of pointers."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> using F = T *[3];

template<class T> struct X {
  int f() const
    requires A<F<T *> *>
  {
    return 1;
  }
  int f() const
    requires(A<T **(*)[3]> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
