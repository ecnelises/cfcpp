/* cf-test
purpose = "Grant access through a nested class template specialization."
clauses = ["class.friend", "temp.friend"]
mode = "run"
result = 42
*/
struct Sw {
  template<class T> struct It;
  template<class U> struct Base {
  protected:
    using Type = U;
  };
  struct H : Base<int> {
    friend struct Sw::It<H>;
  };
  template<class T> struct It {
    using X = typename T::Type;
    X f() { return 42; }
  };
};
int main() { return Sw::It<Sw::H>{}.f(); }
