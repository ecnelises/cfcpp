/* cf-test
purpose = "Form a dependent array alias without instantiating the element body."
clauses = ["temp.inst", "temp.alias"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  static_assert(sizeof(T) != 4);
  T data;
};
template<class T> using A = T[2];
using B = A<Box<int>>;
int main() { return 42; }
