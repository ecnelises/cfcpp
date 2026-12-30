/* cf-test
purpose = "A private member template can be used by the owning class before the definition."
clauses = ["class.static.data", "class.access"]
mode = "run"
result = 42
*/
class X {
  template<class T> static T v;

public:
  static int get() { return v<int>; }
};
template<class U> U X::v = 42;
int main() { return X::get(); }
