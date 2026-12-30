/* cf-test
purpose = "Recover the enclosing function template across a local class."
clauses = ["stmt.if", "class.local"]
mode = "run"
result = 42
*/
struct Big {
  int data;
};
template<class T> int f() {
  struct L {
    static int g() {
      return [] {
        if constexpr (sizeof(T) == 1)
          return T::absent;
        else
          return 42;
      }();
    }
  };
  return L::g();
}
int main() { return f<Big>(); }
