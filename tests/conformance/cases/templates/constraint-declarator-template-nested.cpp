/* cf-test
purpose = "Compose a function pointer inside another template argument."
clauses = ["temp.constr.atomic", "temp.alias", "dcl.decl"]
mode = "run"
result = 42
*/
template<class> struct Tag {};
template<class U>
concept A = (sizeof(Tag<U>) > 0);

template<class T> struct X {
  using P = T(T);
  int f() const
    requires A<Tag<P *>>
  {
    return 1;
  }
  int f() const
    requires(A<Tag<T (*)(T)>> && true)
  {
    return 42;
  }
};

int main() {
  using Y = X<int>;
  return Y{}.f();
}
