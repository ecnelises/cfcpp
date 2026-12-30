/* cf-test
purpose = "Select the valid return expression of a variable template initializer."
clauses = ["stmt.if", "temp.pre"]
mode = "run"
result = 42
*/
struct Big {
  int data;
};
template<class T>
constexpr int n = [] {
  if constexpr (sizeof(T) == 1)
    return T::absent;
  else
    return 42;
}();
int main() { return n<Big>; }
