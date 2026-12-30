/* cf-test
purpose = "Preserve the constant member's qualification."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static constexpr T v = 42;
};
template const int X::v<int>;
int main() { return X::v<int>; }
