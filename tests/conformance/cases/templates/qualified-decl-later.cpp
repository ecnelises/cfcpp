/* cf-test
purpose = "Make later nested class definitions visible in a complete-class context despite their friend declarations."
clauses = ["temp.res", "basic.scope.class", "class.nest"]
mode = "run"
result = 42
*/
template<class T> struct Bag {
  int read() { return Iterator().value; }
  struct Iterator {
    T value = 42;
    friend class Bag<T>;
  };
};
int main() { return Bag<int>{}.read(); }
