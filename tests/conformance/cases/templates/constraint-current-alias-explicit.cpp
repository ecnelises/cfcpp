/* cf-test
purpose = "An alias defined with a template-id can match the injected name."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using Z = X<T>;
  int f() const
    requires A<Z>
  {
    return 1;
  }
  int f() const
    requires(A<X> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f();
}
