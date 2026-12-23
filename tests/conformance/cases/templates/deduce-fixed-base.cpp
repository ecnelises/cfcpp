/* cf-test
purpose = "Deduce only through a base with the required fixed class argument."
clauses = ["temp.deduct.call", "temp.deduct.type"]
mode = "run"
result = 42
*/
template <class Tag, class T> struct Box {};
struct Mix : Box<int, int>, Box<long, char> {};
template <class T> int choose(const Box<long, T> &) {
  return sizeof(T) == 1 ? 42 : 0;
}
int main() { return choose(Mix{}); }
