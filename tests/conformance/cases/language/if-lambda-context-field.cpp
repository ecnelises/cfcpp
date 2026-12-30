/* cf-test
purpose = "Instantiate a default member initializer using a closure."
clauses = ["stmt.if", "temp.inst"]
mode = "run"
result = 42
*/
struct Big {
  int data;
};
template<class T> struct S {
  int n = [] {
    if constexpr (sizeof(T) == 1)
      return T::absent;
    else
      return 42;
  }();
};
int main() { return S<Big>{}.n; }
