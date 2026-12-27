/* cf-test
purpose = "A member class template specialization ignores access checks in its declarator and retains enclosing class access in its body."
clauses = ["temp.spec", "temp.expl.spec", "class.access"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
class Key {
  using Word = int;
};
class Outer {
  static constexpr int secret = 42;
  template <class T> struct Inner {
    static int get() { return 1; }
  };

public:
  static int call();
};
template <> struct Outer::Inner<Key::Word> {
  static int get() { return secret; }
};
int Outer::call() { return Inner<int>::get(); }
int main() { return Outer::call(); }
