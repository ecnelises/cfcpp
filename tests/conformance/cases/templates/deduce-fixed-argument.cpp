/* cf-test
purpose = "Keep conversions for ordinary fixed function parameters and fully specified template ids."
clauses = ["temp.deduct.call", "temp.deduct.type"]
mode = "run"
result = 42
*/
template <class A, class B> struct Box {};
struct Input {
  operator Box<char, long>() const { return {}; }
};
template <class T> int select(Box<char, long>, int n, T v) { return n + v; }
int main() { return select(Input{}, short(34), 8); }
