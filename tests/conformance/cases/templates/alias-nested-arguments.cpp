/* cf-test
purpose = "Form each alias argument in the caller's binding before selecting a result type."
clauses = ["temp.alias", "temp.deduct.type", "dcl.ptr"]
mode = "run"
result = 42
*/
template<class A, class B> using First = A;
template<class T> using Pointer = T *;
template<class T> using Ref = T &;
template<class T, class U> struct Match { static constexpr int n = 20; };
template<class T> struct Match<T, First<Pointer<T>, Ref<T>>> {
  static constexpr int n = 22;
};
int main() { return Match<void, void *>::n + Match<int, int *>::n; }
