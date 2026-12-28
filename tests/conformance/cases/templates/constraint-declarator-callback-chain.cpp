/* cf-test
purpose = "Refer to an array of function pointers through three nested aliases."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T(T);
  using Q = P *;
  using R = Q[2];
  int f() const
    requires A<R &>
  {
    return 1;
  }
  int f() const
    requires(A<T (*(&)[2])(T)> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
