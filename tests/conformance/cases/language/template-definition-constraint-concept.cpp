/* cf-test
purpose = "Match the associated concept of a constrained member function."
clauses = ["temp.mem.func","temp.constr"]
mode = "run"
result = 42
*/
template <class T>
concept C = requires { typename T::type; };
template <class T> struct S {
  int f()
    requires C<T>;
};
template <class T>
int S<T>::f()
  requires C<T>
{
  return 42;
}
struct A {
  using type = int;
};
int main() { return S<A>().f(); }
