/* cf-test
purpose = "The constant template parameter belongs to the injected specialization."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<int N> struct X {
  int f() const
    requires A<X>
  {
    return 1;
  }
  int f() const
    requires(A<X<N>> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<4>;
  return Instance{}.f();
}
