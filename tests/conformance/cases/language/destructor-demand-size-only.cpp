/* cf-test
purpose = "Inspect a specialization size without the destructor body."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  int n = 42;
  ~Box() { T::missing(); }
};
int main() { return sizeof(Box<int>) >= sizeof(int) ? 42 : 1; }
