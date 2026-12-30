/* cf-test
purpose = "Compute the size of the completed nested class from a specialization."
clauses = ["temp.point", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class T> int read() { return sizeof(T) + 41; }
struct Container {
  struct Key;
  inline static int n = read<Key>();
  struct Key {};
};
int main() { return Container::n; }
