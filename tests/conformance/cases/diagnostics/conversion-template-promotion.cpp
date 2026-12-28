/* cf-test
purpose = "A fixed short result of a conversion function template cannot supply an int by promotion."
clauses = ["temp.deduct.conv", "over.ics.user", "over.match.conv"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct Source {
  template<class = void> operator short() const { return 42; }
};
int main() {
  int value = Source{}; // cf-fail
  return value;
}
