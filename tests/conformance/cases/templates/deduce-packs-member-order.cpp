/* cf-test
purpose = "A class member constrained by a refining concept is preferred"
clauses = ["temp.constr.order","over.match.best"]
mode = "run"
result = 42
hosted = false
*/
template <class T>
concept C = sizeof(T) > 0;
template <class T>
concept D = C<T> && sizeof(T) > 1;
template <class T> struct S {
  int f() const
    requires C<T>
  {
    return 0;
  }
  int f() const
    requires D<T>
  {
    return 42;
  }
};
int main() { return S<int>{}.f(); }
