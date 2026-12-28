/* cf-test
purpose = "Compose aliases for an array, a pointer to it and a new array of those pointers."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T[3];
  using Q = P *;
  using R = Q[7];
  int f() const
    requires A<R &>
  {
    return 1;
  }
  int f() const
    requires(A<T (*(&)[7])[3]> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
