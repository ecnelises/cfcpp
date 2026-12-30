/* cf-test
purpose = "Instantiate a static data member that calls a closure."
clauses = ["stmt.if", "temp.inst"]
mode = "run"
result = 42
*/
struct Big {
  int data;
};
template<class T> struct S {
  static constexpr int n = [] {
    if constexpr (sizeof(T) == 1)
      return T::absent;
    else
      return 42;
  }();
};
int main() { return S<Big>::n; }
