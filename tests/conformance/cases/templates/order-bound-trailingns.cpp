/* cf-test
purpose = "Deduce an element from a template-id in the trailing return type."
clauses = ["temp.deduct.type", "dcl.fct"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T x;
};
template <class T> auto read() -> Box<T> { return {42}; }
template <class T> int sum(auto (*f)()->Box<T>) { return f().x; }
int main() { return sum(&read<int>); }
