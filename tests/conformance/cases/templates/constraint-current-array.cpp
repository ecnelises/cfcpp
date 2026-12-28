/* cf-test
purpose = "Add a pointer to an array selected through the current specialization."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using U = T[3];
  int f() const
    requires A<const typename X<T>::U *>
  {
    return 1;
  }
  int f() const
    requires(A<const T (*)[3]> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f();
}
