/* cf-test
purpose = "Retain the class template context in the body of a static member function."
clauses = ["stmt.if", "temp.inst"]
mode = "run"
result = 42
*/
struct Big {
  int data;
};
template<class T> struct S {
  static int f() {
    return [] {
      if constexpr (sizeof(T) == 1)
        return T::absent;
      else
        return 42;
    }();
  }
};
int main() { return S<Big>::f(); }
