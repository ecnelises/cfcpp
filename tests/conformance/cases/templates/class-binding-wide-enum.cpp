/* cf-test
purpose = "A scoped enumeration bit-field can have extra padding."
clauses = ["class.bit"]
mode = "run"
result = 42
*/
enum class E : unsigned char { value = 42 };
template<class T> struct Box {
  T e : 12;
};
int main() {
  Box<E> b{E::value};
  return int(b.e);
}
