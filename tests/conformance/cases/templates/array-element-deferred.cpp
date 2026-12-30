/* cf-test
purpose = "Defer class instantiation for an external array of a specialization."
clauses = ["temp.inst", "dcl.array"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  static_assert(sizeof(T) != 4);
  T data;
};
extern const Box<int> a[];
int main() { return 42; }
