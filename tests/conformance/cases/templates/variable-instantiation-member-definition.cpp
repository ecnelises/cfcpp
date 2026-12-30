/* cf-test
purpose = "Use the out-of-class definition of a member variable template."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static T v;
};
template<class U> U X::v = 42;
template int X::v<int>;
int main() { return X::v<int>; }
