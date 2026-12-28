/* cf-test
purpose = "Compose a pointer to an array formed from a typedef with a type pack."
clauses = ["temp.constr.atomic", "temp.variadic", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class...> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);
template<class... T> struct X {
  typedef Tag<T...> P[2];
  int f() const
    requires A<P *>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<T...> (*)[2]> && true)
  {
    return 42;
  }
};

int main() {
  using Instance = X<int, char>;
  return Instance{}.f();
}
