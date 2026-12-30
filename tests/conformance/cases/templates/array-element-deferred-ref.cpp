/* cf-test
purpose = "Form a reference to a bounded array of a lazy specialization."
clauses = ["temp.inst", "dcl.ref"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  static_assert(sizeof(T) != 4);
  T data;
};
using A = Box<int>[2];
void f(A &);
int main() { return 42; }
