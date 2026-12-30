/* cf-test
purpose = "Instantiate a lambda in a default non-type template argument."
clauses = ["stmt.if", "temp.param"]
mode = "run"
result = 42
*/
struct Big {
  int data;
};
template<class T, int i =
                      [] {
                        if constexpr (sizeof(T) == 1)
                          return T::absent;
                        else
                          return 42;
                      }()>
struct S {
  int n = i;
};
int main() { return S<Big>{}.n; }
