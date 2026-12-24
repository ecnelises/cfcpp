/* cf-test
purpose = "Ignore commas and expressions inside a vendor attribute when deducing a function."
clauses = ["temp.deduct.call", "dcl.attr.grammar"]
mode = "run"
result = 42
*/
template <class T> int f(T x [[acme::params(flag = 3, 1, 2)]], T b) {
  return x + b;
}
int main() { return f(31, 11); }
