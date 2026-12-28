/* cf-test
purpose = "Keep independent class and member value bindings in a variable template."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... I> struct X {
  template<int... J> static constexpr int value = ((I + J) + ... + 0);
};
int main() { return X<11, 22>::value<3, 6>; }
