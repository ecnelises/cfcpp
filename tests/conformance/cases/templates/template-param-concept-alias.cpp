/* cf-test
purpose = "Allow an alias template to consume a concept argument."
clauses = ["temp.arg.template", "temp.alias"]
mode = "run"
result = 42
years = [26]
*/
template <class>
concept Yes = true;
template <bool> struct Box {
  int n;
};
template <template <class> concept C> using A = Box<C<int>>;
int main() {
  A<Yes> a{42};
  return a.n;
}
