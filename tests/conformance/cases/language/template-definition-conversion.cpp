/* cf-test
purpose = "Define an explicit conversion to the class template type argument."
clauses = ["temp.mem.func","class.conv.fct"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T n;
  explicit operator T() const;
};
template <class U> Box<U>::operator U() const { return n; }
int main() { return int(Box<int>{42}); }
