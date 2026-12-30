/* cf-test
purpose = "Permit an explicit instantiation naming a private member."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
class X {
  template<class T> static inline T v = 42;

public:
  static int get() { return v<int>; }
};
template int X::v<int>;
int main() { return X::get(); }
