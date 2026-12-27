/* cf-test
purpose = "A friend class template can access a private member type in its fields, aliases, and member templates."
clauses = ["temp.friend", "class.friend", "class.access"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
template <class T> struct Friend;
class Secret {
  using Word = int;
  template <class> friend struct Friend;
};
template <class T> struct Friend {
  using W = typename T::Word;
  W value;
  template <class U, class = typename U::Word> static int extra(int) {
    return 2;
  }
  template <class U> static int extra(...) { return 99; }
};
int main() {
  Friend<Secret> f{40};
  return f.value + Friend<Secret>::extra<Secret>(0);
}
