/* cf-test
purpose = "Deduce the type argument of a class template in a return type."
clauses = ["over.over","temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T n;
};
template <class T> Box<T> get() { return {42}; }
int main() {
  Box<int> (*p)() = get;
  return p().n;
}
