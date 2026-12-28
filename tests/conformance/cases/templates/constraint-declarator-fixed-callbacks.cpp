/* cf-test
purpose = "Take a pointer to a fixed array of function pointers."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

using P = int (*[3])(int);

template<class T> struct X {
  int f() const
    requires A<P *>
  {
    return 1;
  }
  int f() const
    requires(A<int (*(*)[3])(int)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
