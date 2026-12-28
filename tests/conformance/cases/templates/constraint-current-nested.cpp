/* cf-test
purpose = "Select a member through the enclosing template-id and its nested class."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T;
  struct Y {
    using P = T *;
    int f() const
      requires A<typename X<T>::Y::P>
    {
      return 1;
    }
    int f() const
      requires(A<T *> && true)
    {
      return 42;
    }
  };
};

int main() {
  using Instance = X<int>::Y;
  return Instance{}.f();
}
