/* cf-test
purpose = "Keep the name of a nested class that declares the enclosing class as a friend."
clauses = ["temp.res", "temp.friend", "class.nest"]
mode = "run"
result = 42
*/
template<class T> struct Bag {
  class Iterator {
    friend class Bag;
    T value = 42;
  public:
    Iterator() = default;
  };
  Iterator end() const { return Iterator(); }
  int read() const { return end().value; }
};
int main() { return Bag<int>{}.read(); }
