/* cf-test
purpose = "Retain the template context in an instantiated nested class."
clauses = ["stmt.if", "temp.inst"]
mode = "run"
result = 42
*/
struct Big {
  int data;
};
template<class T> struct S {
  struct M {
    static_assert([] {
      if constexpr (sizeof(T) == 1)
        return T::absent;
      else
        return 42;
    }() == 42);
  };
};
S<Big>::M x;
int main() { return 42; }
