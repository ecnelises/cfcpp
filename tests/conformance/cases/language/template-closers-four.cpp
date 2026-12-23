/* cf-test
purpose = "Close two pairs of nested template argument lists with adjacent tokens."
clauses = ["temp.names","temp.arg.type"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T value;
};
using B = Box<Box<Box<Box<int>>>>;
int main() {
  B a{{{{42}}}};
  return a.value.value.value.value;
}
