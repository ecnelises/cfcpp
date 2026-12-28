/* cf-test
purpose = "Form a pointer to an array data member through an array alias."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T[3];
  int f() const
    requires A<P X::*>
  {
    return 1;
  }
  int f() const
    requires(A<T (X::*)[3]> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
