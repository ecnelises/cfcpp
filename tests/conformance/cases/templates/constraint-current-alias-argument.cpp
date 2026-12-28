/* cf-test
purpose = "Use a qualified member alias as a current template argument."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T;
  using Q = T *;
  using Y = X;
  int f() const
    requires A<typename X<Y::P>::Q>
  {
    return 1;
  }
  int f() const
    requires(A<T *> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f();
}
