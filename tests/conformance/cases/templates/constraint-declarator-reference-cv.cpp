/* cf-test
purpose = "Ignore cv on an aliased reference and preserve the referent qualification."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T *const &;
  int f() const
    requires A<volatile P &&>
  {
    return 1;
  }
  int f() const
    requires(A<T *const &> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
