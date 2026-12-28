/* cf-test
purpose = "An alias of the injected class denotes the full specialization."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using Y = X;
  int f() const
    requires A<Y>
  {
    return 1;
  }
  int f() const
    requires(A<X<T>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f();
}
