/* cf-test
purpose = "Compare qualified references to the enclosing specialization."
clauses = ["temp.constr.atomic", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  int f() const
    requires A<const X &>
  {
    return 1;
  }
  int f() const
    requires(A<const X<T> &> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int>;
  return Instance{}.f();
}
