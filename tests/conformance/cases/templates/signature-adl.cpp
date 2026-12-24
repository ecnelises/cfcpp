/* cf-test
purpose = "Discard a missing dependent call and find the hidden friend for a valid argument."
clauses = ["temp.deduct", "over.match", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace test {
struct X {
  friend int probe(X) { return 21; }
};
} // namespace test
template <class T> auto read(T x) -> decltype(probe(x)) { return probe(x); }
int read(...) { return 21; }
int main() { return read(0) + read(test::X{}); }
