/* cf-test
purpose = "Match an out-of-class member operator template with a leading result to its trailing declaration"
clauses = ["temp.over.link", "temp.mem"]
mode = "run"
result = 42
*/
struct Result { int n; };
template<class U> struct Base {
  template<class T> auto operator|(T const& value) const -> Result;
};
struct Input : Base<Input> {};
template<class X> template<class Y>
Result Base<X>::operator|(Y const& v) const { return {v}; }
int main() { return (Input{} | 42).n; }
