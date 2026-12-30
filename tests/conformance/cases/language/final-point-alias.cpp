/* cf-test
purpose = "Resolve a dependent nested type after the class has been defined."
clauses = ["temp.point", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class T> int read() {
  using Value = typename T::Type;
  return sizeof(Value) * 10 + 2;
}
struct Container {
  struct Key;
  inline static int n = read<Key>();
  struct Key {
    using Type = int;
  };
};
int main() { return Container::n; }
