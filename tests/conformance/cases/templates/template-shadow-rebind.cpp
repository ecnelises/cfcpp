/* cf-test
purpose = "A spelling used only on the original class template is available to a later member template head."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> struct Box { template<class U> U get(U); };
template<class V>
template<class T>
T Box<V>::get(T value) { return value; }
int main() {
  Box<char> box;
  return box.get<int>(42);
}
