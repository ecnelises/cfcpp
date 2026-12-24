/* cf-test
purpose = "Match a partial specialization on a concept argument."
clauses = ["temp.arg.template", "temp.spec.partial"]
mode = "run"
result = 42
years = [26]
*/
template <class>
concept Yes = true;
template <template <class> concept> struct Box {};
template <class> struct Answer;
template <template <class> concept C> struct Answer<Box<C>> {
  static constexpr int value = C<int> ? 42 : 1;
};
int main() { return Answer<Box<Yes>>::value; }
