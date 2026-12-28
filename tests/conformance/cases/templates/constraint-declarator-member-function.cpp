/* cf-test
purpose = "Form a pointer to a const member function through a function alias."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T(T) const;
  int f() const
    requires A<P X::*>
  {
    return 1;
  }
  int f() const
    requires(A<T (X::*)(T) const> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
