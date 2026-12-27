/* cf-test
purpose = "Specialize and instantiate exported global and namespaced nested member class templates with defaults across a module boundary."
clauses = ["temp.expl.spec", "temp.explicit", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/nested_member_class.cppm"]
*/
import nested_member_class;

template <> template <> struct Outer<>::Inner<> {
  static constexpr int value = 10;
  int read() const { return value; }
};

namespace api {
template <> template <> struct Box<long>::Cell<short> {
  static constexpr int value = 11;
};
} // namespace api

template struct Outer<short>::Inner<int>;

int main() {
  Outer<int>::Inner<long> a;
  Outer<>::Inner<> b;
  Outer<short>::Inner<int> c;
  return a.read() + b.read() + c.read() + api::Box<long>::Cell<short>::value;
}
