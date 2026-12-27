/* cf-test
purpose = "A hidden friend, a derived template, and a public using-declaration can access protected or private member types."
clauses = ["class.access", "class.friend", "class.protected", "namespace.udecl"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
class Secret {
  using Word = int;
  template <class T>
  friend typename T::Word hidden_pick(T *, int) {
    return 10;
  }
  template <class T> friend int hidden_pick(T *, ...) { return 1; }
};
struct Base {
protected:
  using Word = int;
};
struct Exposed : private Base {
public:
  using Base::Word;
};
template <class T> struct Derived : Base {
  typename T::Word value;
  static int check() { return 12; }
};
template <class T> using WordOf = typename T::Word;
int main() {
  Secret *s = nullptr;
  WordOf<Exposed> a = 20;
  Derived<Base> d{{}, 0};
  return hidden_pick(s, 0) + a + d.check();
}
